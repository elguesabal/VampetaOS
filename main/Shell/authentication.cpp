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
	while (!this->logged_in && this->user.empty()) {
		if (Sd::size_file("/etc/passwd") > 0) {
			if (this->login_shell() != ESP_OK) return (ESP_FAIL);
		} else {
			if (this->create_user_shell() != ESP_OK) return (ESP_FAIL);
		}
	}
	this->printf("\n");
	return (ESP_OK);
}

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
	return (ESP_OK);
}

esp_err_t	Shell::create_user_shell(void) {
	this->printf("Enter the username and password you will use to log in to the system.\n");
	std::string name = this->readline("Your name: ");
	if (name.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
	std::string user = this->readline("Pick a username: ");
	if (user.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
	std::string password = this->readline("Choose a password: ");
	if (password.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
	std::string confirm_password = this->readline("Pick a username: ");
	if (confirm_password.empty()) {
		this->printf("ERROR readline\n");
		return (ESP_FAIL);
	}
	// if (passwd == confirm_password)
	Sd::write_file_append("/etc/passwd", (user + ":" + password + ":" + name + ":/home/" + user).c_str());
	this->logged_in = true;
	this->user = user;
	this->pwd = "/home/" + user;
	return (ESP_OK);
}

// username:password:UID:GID:GECOS:HOME:SHELL
// username:password:GECOS:HOME