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
 * @param user USUARIO A SER PROCURADO EM /etc/shadow
 * @return RETORNA true SE O USUARIO TIVER UMA SENHA DEFINIDA
 * @return RETORNA false SE read_file FALHAR
 * @return RETORNA false SE O USUARIO NAO TIVER UMA SENHA DEFINIDA
*/
bool	Shell::passwd_user_exists(const std::string &user) { // FUNCIONA MESMO COM A SENHA SENDO "!" ?????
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

/**
 * @author elguesabal
 * @brief METODO QUE TROCA A SENHA DE UM USUARIO JA COM SENHA
//  * @return RETORNA true SE O USUARIO TIVER UMA SENHA DEFINIDA
//  * @return RETORNA false SE read_file FALHAR
//  * @return RETORNA false SE O USUARIO NAO TIVER UMA SENHA DEFINIDA
*/
bool	Shell::passwd_change_password(void) {
::printf("TEM SENHA\n");
	std::string current_password = this->readline("Current password: ");
	// std::string shadow_password = this->???();
	// if (current_password != shadow_password) {
	// 	this->printf("passwd: Authentication token manipulation error.\n");
	// 	return (false);
	// }
	std::string new_password = this->readline("New password: ");
	std::string retype_password = this->readline("Retype new password: ");
// (void)current_password;
// (void)new_password;
// (void)retype_password;
	return (true);
}

/**
 * @author elguesabal
 * @brief METODO QUE ADICIONA UMA SENHA A UM USUARIO QUE NAO TEM SENHA
 * @return RETORNA true SE O FOR DEFINIDO UMA SENHA AO USUARIO
 * @return RETORNA false SE NENHUMA SENHA FOR INFORMADA
 * @return RETORNA false SE A NOVA SENHA E A SENHA DE CONFIRMACAO NAO FOREM IDENTICAS
 * @return RETORNA false SE write_file_append FALHAR
*/
bool	Shell::passwd_set_password(void) {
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
	// time_t timestamp = time(NULL);
	// long lastchg = timestamp / 86400;
	// if (!Sd::write_file_append("/etc/shadow", (this->user + ":" + password + ":" + std::to_string(lastchg) + ":0:99999:7:::\n").c_str())) { // AKI EU DEVO ENCONTRAR O USUARIO E MODIFICAR
	// 	this->printf("passwd: Authentication token manipulation error.\n");
	// 	return (false);
	// }
	return (true);
}

// passwd: password updated successfully
// passwd: Authentication token manipulation error
// passwd: password unchanged

// bool	passwd_get_user(const std::string &user);
// bool	passwd_change_password(const std::string &user, const std::string &password);
// bool	passwd_add_user(const std::string &user, const std::string &password);
// bool	passwd_remove_user(const std::string &user);


// quero criar um metodo q leia o arquivo /etc/shadow e procure por um usuario e obtenha a senha bruta dele



// COMECANDO A CRIAR UM ATUALIZADOR DE SENHA
// bool	Shell::passwd_update_shadow(const std::string &password_hash) {
// 	std::string content;
// 	if (!Sd::read_file("/etc/shadow", content)) return (false);

// 	time_t timestamp = time(NULL);
// 	if (timestamp < 1577836800) return (false);

// 	std::string lastchange = std::to_string(timestamp / 86400);

// 	size_t pos = 0;
// 	bool found = false;

// 	while (pos < content.size()) {
// 		size_t end = content.find('\n', pos);

// 		if (end == std::string::npos) end = content.size();

// 		size_t separator1 = content.find(':', pos);

// 		if (separator1 != std::string::npos && separator1 < end) {
// 			size_t separator2 = content.find(':', separator1 + 1);

// 			if (separator2 != std::string::npos && separator2 < end) {
// 				if (content.compare(pos, separator1 - pos, this->user) == 0) {
// 					// Substitui o campo password.
// 					content.replace( separator1 + 1, separator2 - separator1 - 1, password_hash);

// 					// Atualiza o campo lastchange.
// 					size_t separator3 = content.find(':', separator2 + 1);

// 					if (separator3 == std::string::npos || separator3 >= end) return (false);

// 					content.replace(separator2 + 1, separator3 - separator2 - 1, lastchange);
// 					found = true;
// 					break;
// 				}
// 			}
// 		}
// 		pos = end + 1;
// 	}

// 	if (!found) return (false);

// 	// Aqui você precisa persistir o conteúdo atualizado.
// 	// Utilize uma operação de substituição segura do arquivo.

// 	return (true);
// }