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
	this->user = user;	// DEVO LER O ARQUIVO /etc/passwd E TIRAR ESSAS INFORMACOES DE LA
	this->path = "/home/" + user;
	// if (this->passwd() != 0) return (ESP_FAIL); // DEVO FAZER ISSO?		// FALTA SALVAR A SENHA
	this->logged_in = true;

// this->user = passwd_user
// this->password = passwd_password
// this->uid = passwd_uid
// this->gid = passwd_gid
// this->gecos = passwd_gecos
// this->path = passwd_home
// username:password:UID:GID:GECOS:HOME

	return (ESP_OK);
}