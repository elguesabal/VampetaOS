/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/passwd.cpp                                                |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  passwd                                                                    |
  |                                                                            |
  |                                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO passwd
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::passwd(void) {
	this->printf("Changing password for %s.\n", this->user.c_str());
	if (this->passwd_user_exists(this->user)) {
		if (this->passwd_change_password()) {
			this->printf("passwd: password updated successfully\n");
			return (0);
		} else {
			this->printf("passwd: password unchanged\n");
			return (1);
		}
	} else {
		if (this->passwd_set_password()) {
			this->printf("passwd: password updated successfully\n");
			return (0);
		} else {
			this->printf("passwd: password unchanged\n");
			return (1);
		}
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO VERIFICAR SE O USUARIO TEM UMA SENHA DEFINIDA
 * @return RETORNA true SE O USUARIO TIVER UMA SENHA DEFINIDA
 * @return RETORNA false SE read_file FALHAR
 * @return RETORNA false SE O USUARIO NAO TIVER UMA SENHA DEFINIDA
*/
bool	Shell::passwd_user_exists(const std::string &user) {
	std::string content;
	if (!Sd::read_file("/etc/shadow", content)) return (false);
	size_t pos = 0;
	while (pos < content.size()) {
		size_t end = content.find('\n', pos);
		if (end == std::string::npos) end = content.size();
		size_t separator = content.find(':', pos);
		if (separator != std::string::npos && separator < end) {
			if (content.compare(pos, separator - pos, user) == 0) return (true);
		}
		pos = end + 1;
	}
	return (false);
}

bool	Shell::passwd_change_password(void) {
::printf("TEM SENHA\n");
	// std::string current_password = this->readline("Current password: ");
	// std::string new_password = this->readline("New password: ");
	// std::string new_password = this->readline("Retype new password: ");
	return (true);
}

bool	Shell::passwd_set_password(void) { // AINDA NAO TERMINADO
::printf("NAO TEM SENHA\n");
	std::string password = this->readline("New password: ");
	std::string confirm_password = this->readline("Confirm password: ");
	if (password.empty() && confirm_password.empty()) {
		this->printf("No password has been supplied.\n");
		return (false);
	}
	if (password != confirm_password) {
		this->printf("Sorry, passwords do not match.\n");
		return (false);
	}
	return (true);
}

// passwd: password updated successfully
// passwd: Authentication token manipulation error
// passwd: password unchanged

// bool	passwd_get_user(const std::string &user);
// bool	passwd_change_password(const std::string &user, const std::string &password);
// bool	passwd_add_user(const std::string &user, const std::string &password);
// bool	passwd_remove_user(const std::string &user);