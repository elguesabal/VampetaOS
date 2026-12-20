/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/authentication.cpp                                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  authentication_shell                                                      |
  |  login_shell                                                               |
  |  create_user_shell                                                         |
  |  get_user_passwd                                                           |
  |  get_user_shadow                                                           |
  |  save_user_shell                                                           |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO LOGIN DO TERMINAL
 * @return RETORNA ESP_OK CASO O LOGIN SEJA FEITO OU O PRIMEIRO USUARIO CRIADO
 * @return RETORNA ESP_FAIL CASO this->login_shell FALHE
 * @return RETORNA ESP_FAIL CASO this->create_user_shell FALHE
*/
esp_err_t	Shell::authentication_shell(void) {
	this->printf("VampetaOS 1.0 tty%d\n\n", 0);
	std::vector<std::string> passwd = Sd::read_file_lines("/etc/passwd");
	while (this->logged_in != true) {
		if (passwd.size() > 1) {
			if (this->login_shell() == ESP_OK) this->logged_in = true;
		} else {
			if (this->create_user_shell() == ESP_OK) this->logged_in = true;
		}
	}
	this->save_environment();
	this->printf("\n");
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief RECEBE OS INPUTS E FAZ O LOGIN DO USUARIO
 * @return RETORNA ESP_OK EM CASO DE LOGIN COM SUCESSO
 * @return RETORNA ESP_FAIL SE NENHUM USER FOR INFORMADO
 * @return RETORNA ESP_FAIL SE NENHUMA SENHA FOR INFORMADA
 * @return RETORNA ESP_FAIL SE NENHUM USUARIO FOR ENCONTRADO EM /etc/passwd
 * @return RETORNA ESP_FAIL SE A SENHA ESTIVER INCORRETA
 * @return RETORNA ESP_FAIL SE save_user_shell FALHAR
*/
esp_err_t	Shell::login_shell(void) {
	std::string user = this->readline("login: ");
	if (user.empty()) {
		this->printf("No username entered\n");
		return (ESP_FAIL);
	}
	std::string password = this->readline("password: ");
	if (password.empty()) {
		this->printf("No password entered\n");
		return (ESP_FAIL);
	}
	std::string passwd_user = this->get_user_passwd(user);
	if (passwd_user.empty()) {
		this->printf("Login incorrect\n");
		return (ESP_FAIL);
	}
	std::string shadow_user = this->get_user_shadow(user);
	std::string stored_password;
	size_t start = shadow_user.find(':');
	if (start != std::string::npos) {
		size_t end = shadow_user.find(':', start + 1);
		if (end != std::string::npos) stored_password = shadow_user.substr(start + 1, end - start - 1);
	}
	if (stored_password != password) {
		this->printf("Login incorrect\n");
		return (ESP_FAIL);
	}
	if (!this->save_user_shell(passwd_user)) return (ESP_FAIL);
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief RECEBE OS INPUTS E CRIA O PRIMEIRO USUARIO
 * @return RETORNA ESP_OK EM CASO DE CRIAR O USUARIO COM SUCESSO
 * @return RETORNA ESP_FAIL SE useradd FALHAR
 * @return RETORNA ESP_FAIL SE O NOVO USUARIO CRIADO NAO FOR ENCONTRADO EM /etc/shadow
 * @return RETORNA ESP_FAIL SE passwd_update_shadow FALHAR
*/
esp_err_t	Shell::create_user_shell(void) {
	this->printf("Enter the username and password you will use to log in to the system.\n");
	std::string name;
	while (name.empty()) {
		name = this->readline("Your name: ");
		if (name.empty()) this->printf("Name cannot be empty.\n");
	}
	std::string user;
	while (user.empty()) {
		user = this->readline("Pick a username: ");
		if (user.empty()) this->printf("Username cannot be empty.\n");
	}
	std::string password;
	while (password.empty()) {
		password = this->readline("Choose a password: ");
		if (password.empty()) this->printf("Password cannot be empty.\n");
	}
	std::string confirm_password;
	while (confirm_password != password) {
		confirm_password = this->readline("Confirm your password: ");
		if (confirm_password != password) this->printf("Passwords do not match.\n");
	}
	char *argv[] = { (char *)"useradd", (char *)"-m", (char *)"-c", (char *)name.c_str(), (char *)user.c_str(), NULL };
	if (this->useradd(5, argv, NULL) != 0) return (ESP_FAIL);
	if (!this->save_user_shell(this->get_user_passwd(user))) return (ESP_FAIL);
	std::vector<std::string> shadow = Sd::read_file_lines("/etc/shadow");
	std::string shadow_user = this->passwd_get_user_line(shadow);
	if (shadow_user.empty()) {
		this->printf("user not found in /etc/shadow file\n");
		return (ESP_FAIL);
	}
	if (!this->passwd_update_shadow(shadow, shadow_user, password)) {
		this->printf("passwd: Authentication token manipulation error\n");
		return (ESP_FAIL);
	}
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief PROCURA UM USUARIO NO ARQUIVO /etc/passwd E RETORNA
 * @param user NOME DO USUARIO QUE FOI CRIADO
 * @return RETORNA A LINHA DO USUARIO
 * @return RETORNA UMA STRING VAZIA CASO O USUARIO NAO EXISTA OU OCORRA UM ERRO
*/
std::string	Shell::get_user_passwd(const std::string &user) {
	std::vector<std::string> passwd = Sd::read_file_lines("/etc/passwd");
	if (passwd.empty() || user.empty()) return ("");
	for (size_t i = 0; i < passwd.size(); i++) {
		size_t separator = passwd[i].find(':');
		if (separator == std::string::npos) continue;
		if (passwd[i].compare(0, separator, user) == 0) return (passwd[i]);
	}
	return ("");
}

/**
 * @author elguesabal
 * @brief PROCURA UM USUARIO NO ARQUIVO /etc/shadow E RETORNA
 * @param user NOME DO USUARIO QUE FOI CRIADO
 * @return RETORNA A LINHA DO USUARIO
 * @return RETORNA UMA STRING VAZIA CASO O USUARIO NAO EXISTA OU OCORRA UM ERRO
*/
std::string	Shell::get_user_shadow(const std::string &user) {
	std::vector<std::string> shadow = Sd::read_file_lines("/etc/shadow");
	if (shadow.empty() || user.empty()) return ("");
	for (size_t i = 0; i < shadow.size(); i++) {
		size_t separator = shadow[i].find(':');
		if (separator == std::string::npos) continue;
		if (shadow[i].compare(0, separator, user) == 0) return (shadow[i]);
	}
	return ("");
}

/**
 * @author elguesabal
 * @brief SALVA OS DADOS DO USUARIO NO ATUAL SHELL
 * @param passwd_user LINHA COM OS DADOS DO USUARIO NO ARQUIVO /etc/passwd
 * @return RETORNA ESP_OK EM CASO DE SUCESSO AO SALVAR OS DADOS DO USUARIO NO SHELL
 * @return RETORNA ESP_FAIL SE AS INFORMACOES DO USUARIO FOREM INVALIDAS
*/
bool	Shell::save_user_shell(const std::string &passwd_user) {
	std::vector<std::string> fields;
	size_t start = 0;
	size_t separator;
	while ((separator = passwd_user.find(':', start)) != std::string::npos) {
		fields.push_back(passwd_user.substr(start, separator - start));
		start = separator + 1;
	}
	fields.push_back(passwd_user.substr(start));
	if (fields.size() != 6) {
		this->printf("Invalid passwd entry.\n");
		return (false);
	}
	this->user = fields[0];
	this->uid = static_cast<uid_t>(std::strtoul(fields[2].c_str(), NULL, 10));
	this->gid = static_cast<gid_t>(std::strtoul(fields[3].c_str(), NULL, 10));
	this->gecos = fields[4];
	this->home = fields[5];
	this->path = this->home;
	return (true);
}

/**
 * @author elguesabal
 * @brief SALVA AS VARIAVEIS DE AMBIENTE DENTRO DE this->environment
*/
void	Shell::save_environment(void) {
// this->environment.push_back("NAME=" + this->gecos);
// this->environment.push_back("PWD=" + this->path);
// this->environment.push_back("HOME=" + this->home);
// this->environment.push_back("USER=" + this->user);
	this->environment.push_back({"NAME", this->gecos, true});
	this->environment.push_back({"PWD", this->path, true});
	this->environment.push_back({"HOME", this->home, true});
	this->environment.push_back({"USER", this->user, true});
	std::vector<std::string> lines = Sd::read_file_lines("/shell/ENVIRONMENT"); // AKI EU TENHO Q TOMAR CUIDADO PARA NAO TER MAIS DE UMA VARIAVEL COM O MESMO NOME
	for (int i = 0; i < lines.size(); i++) {
// if (lines[i][0] == '#') continue;
// this->environment.push_back(lines[i]);
		if (lines[i].empty() || lines[i][0] == '#') continue;
		size_t separator = lines[i].find('=');
		if (separator == std::string::npos) continue;
		Variable variable;
		variable.name = lines[i].substr(0, separator);
		variable.value = lines[i].substr(separator + 1);
		variable.exported = true;
		this->environment.push_back(variable);
	}
}