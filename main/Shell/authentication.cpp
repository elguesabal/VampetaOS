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
	while (!this->logged_in) {
		if (passwd.size() > 1) {
			if (this->login_shell() != ESP_OK) return (ESP_FAIL);
		} else {
			if (this->create_user_shell() != ESP_OK) return (ESP_FAIL);
		}
	}
	this->printf("\n");
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief 
 * @return RETORNA ESP_OK 
*/
esp_err_t	Shell::login_shell(void) {
	std::string user = this->readline("login: ");
	if (user.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
	std::string password = this->readline("password: ");
	if (password.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
// FAZER VERIFICACAO DE USUARIO E SENHA
	this->logged_in = true;
	this->user = user;
	this->path = "/home/" + user;
	return (ESP_OK);
}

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
	this->command.command = "useradd";
	this->command.args.push_back("-m");
	this->command.args.push_back("-c");
	this->command.args.push_back(name);
	this->command.args.push_back(user);
	if (this->useradd() != 0) return (ESP_FAIL);
	std::string passwd_user = this->get_user_passwd(user);
	// this->user = user;	// DEVO LER O ARQUIVO /etc/passwd E TIRAR ESSAS INFORMACOES DE LA
// this->user = ???;
// this->password = ???;
// this->uid = ???;
// this->gid = ???;
// this->gecos = ???;
// this->home = ???;
// username:password:UID:GID:GECOS:HOME
	// this->path = "/home/" + user;

	// this.command.command = "passwd";
	// this->command.args.clear();
	// if (this->passwd() != 0) return (ESP_FAIL); // DEVO FAZER ISSO?		// FALTA SALVAR A SENHA
	if (!this->save_user_shell(passwd_user)) return (ESP_FAIL); // PAREI AKI TESTANDO ESSE METODO
::printf("user: %s\n", this->user.c_str());
::printf("password: %s\n", this->password.c_str());
::printf("uid: %u\n", static_cast<unsigned int>(this->uid));
::printf("gid: %u\n", static_cast<unsigned int>(this->gid));
::printf("gecos: %s\n", this->gecos.c_str());
::printf("home: %s\n", this->home.c_str());
::printf("path: %s\n", this->path.c_str());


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
	this->logged_in = true;
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief PROCURA UM USUARIO NO VECTOR RECEBIDO E RETORNA SUA LINHA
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
	this->password = fields[1];
	this->uid = static_cast<uid_t>(std::strtoul(fields[2].c_str(), NULL, 10));
	this->gid = static_cast<gid_t>(std::strtoul(fields[3].c_str(), NULL, 10));
	this->gecos = fields[4];
	this->home = fields[5];
	this->path = this->home;
	return (true);
}