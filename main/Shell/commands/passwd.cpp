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
  |  passwd_get_user_line                                                      |
  |  passwd_user_has_password                                                  |
  |  passwd_set_password                                                       |
  |  passwd_change_password                                                    |
  |  passwd_update_shadow                                                      |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO passwd
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE O USUARIO NAO FOR ENCONTRADO DENTRO DO ARQUIVO /etc/shadow
 * @return RETORNA 1 SE passwd_set_password FALHAR
 * @return RETORNA 1 SE passwd_change_password FALHAR
*/
int	Shell::passwd(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argv;
	(void)argenv;
	this->printf("Changing password for %s.\n", this->user.c_str());
	std::vector<std::string> shadow = Sd::read_file_lines("/etc/shadow");
	std::string shadow_user = this->passwd_get_user_line(shadow);
	if (shadow_user.empty()) {
		this->printf("passwd: user not found in shadow file\n");
		return (1);
	}
	if (!this->passwd_user_has_password(shadow_user)) {
		if (this->passwd_set_password(shadow, shadow_user)) {
			this->printf("passwd: password updated successfully\n");
			return (0);
		}
	} else {
		if (this->passwd_change_password(shadow, shadow_user)) {
			this->printf("passwd: password updated successfully\n");
			return (0);
		}
	}
	this->printf("passwd: password unchanged\n");
	return (1);
}

/**
 * @author elguesabal
 * @brief PROCURA UM USUARIO NO VECTOR RECEBIDO E RETORNA SUA LINHA
 * @param shadow ARQUIVO /etc/shadow ARMAZENADO EM UM VECTOR
 * @return RETORNA A LINHA DO USUARIO
 * @return RETORNA UMA STRING VAZIA CASO O USUARIO NAO EXISTA OU OCORRA UM ERRO
*/
std::string	Shell::passwd_get_user_line(std::vector<std::string> &shadow) {
	if (shadow.empty() || this->user.empty()) return (""); // DEVERIA LER A VARIAVEL DE AMBIENTE $USER
	for (size_t i = 0; i < shadow.size(); i++) {
		size_t separator = shadow[i].find(':');
		if (separator == std::string::npos) continue;
		if (shadow[i].compare(0, separator, this->user) == 0) return (shadow[i]);
	}
	return ("");
}

/**
 * @author elguesabal
 * @brief VERIFICA SE O USUARIO CONTEM UMA SENHA
 * @param shadow_user LINHA CORRESPONDENTE AO USUARIO NO ARQUIVO /etc/shadow
 * @return RETORNA true SE O USUARIO JA TIVER UMA SENHA DEFINIDA
 * @return RETORNA false FOR UM USUARIO INVALIDO E NAO TIVER 1 SEPARADOR ":"
 * @return RETORNA false FOR UM USUARIO INVALIDO E NAO TIVER 2 SEPARADORES ":"
 * @return RETORNA false SE AINDA NAO TIVER UMA SENHA DEFINIDA
*/
bool	Shell::passwd_user_has_password(const std::string &shadow_user) {
	size_t separator1 = shadow_user.find(':');
	if (separator1 == std::string::npos) return (false);
	size_t separator2 = shadow_user.find(':', separator1 + 1);
	if (separator2 == std::string::npos) return (false);
	std::string password = shadow_user.substr(separator1 + 1, separator2 - separator1 - 1);
	return (!password.empty() && password != "!");
}

/**
 * @author elguesabal
 * @brief METODO QUE ADICIONA UMA SENHA A UM USUARIO QUE NAO TEM SENHA
 * @param shadow CONTEUDO DO ARQUIVO /etc/shadow ARMAZENADO EM UM VECTOR
 * @param shadow_user LINHA CORRESPONDENTE AO USUARIO NO ARQUIVO /etc/shadow
 * @return RETORNA true SE O FOR DEFINIDO UMA SENHA AO USUARIO
 * @return RETORNA false SE NENHUMA SENHA FOR INFORMADA
 * @return RETORNA false SE A NOVA SENHA E A SENHA DE CONFIRMACAO NAO FOREM IDENTICAS
 * @return RETORNA false SE passwd_update_shadow FALHAR
*/
bool	Shell::passwd_set_password(std::vector<std::string> &shadow, const std::string &shadow_user) {
	std::string password = this->readline("New password: ");
	std::string confirm_password = this->readline("Confirm password: ");
	if (password.empty() && confirm_password.empty()) {
		this->printf("passwd: No password has been supplied\n");
		return (false);
	}
	if (password != confirm_password) {
		this->printf("passwd: Sorry, passwords do not match\n");
		return (false);
	}
	if (!this->passwd_update_shadow(shadow, shadow_user, password)) {
		this->printf("passwd: Authentication token manipulation error\n");
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief METODO QUE TROCA A SENHA DE UM USUARIO JA COM SENHA
 * @param shadow CONTEUDO DO ARQUIVO /etc/shadow ARMAZENADO EM UM VECTOR
 * @param shadow_user LINHA CORRESPONDENTE AO USUARIO NO ARQUIVO /etc/shadow
 * @return RETORNA true SE A SENHA FOR ALTERADA COM SUCESSO
 * @return RETORNA false FOR UM USUARIO INVALIDO E NAO TIVER 2 SEPARADORES ":"
 * @return RETORNA false SE A SENHA ATUAL INFORMADA NAO CORRESPONDER A SENHA ATUAL RESGISTRADA EM /etc/shadow
 * @return RETORNA false SE NENHUMA SENHA FOR INFORMADA
 * @return RETORNA false SE A NOVA SENHA E A SENHA DE CONFIRMACAO NAO FOREM IDENTICAS
 * @return RETORNA false SE passwd_update_shadow FALHAR
*/
bool	Shell::passwd_change_password(std::vector<std::string> &shadow, const std::string &shadow_user) {
	std::string current_password = this->readline("Current password: ");
	size_t separator1 = shadow_user.find(':');
	size_t separator2 = shadow_user.find(':', separator1 + 1);
	if (separator1 == std::string::npos || separator2 == std::string::npos) {
		errno = EINVAL;
		return (false);
	}
	std::string stored_password = shadow_user.substr(separator1 + 1, separator2 - separator1 - 1);
	if (stored_password != current_password) {
		this->printf("passwd: Authentication token manipulation error\n");
		return (false);
	}
	std::string new_password = this->readline("New password: ");
	std::string retype_password = this->readline("Retype new password: ");
	if (new_password.empty() && retype_password.empty()) {
		this->printf("passwd: No password has been supplied\n");
		return (false);
	}
	if (new_password != retype_password) {
		this->printf("passwd: Sorry, passwords do not match\n");
		return (false);
	}
	if (!this->passwd_update_shadow(shadow, shadow_user, new_password)) {
		this->printf("passwd: Authentication token manipulation error\n");
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief ATUALIZA O ARQUIVO /etc/shadow
 * @param shadow CONTEUDO DO ARQUIVO /etc/shadow ARMAZENADO EM UM VECTOR
 * @param shadow_user LINHA CORRESPONDENTE AO USUARIO NO ARQUIVO /etc/shadow
 * @param password NOVA SENHA DO USUARIO
 * @return RETORNA true SE O ARQUIVO FOR ATUALIZADO COM SUCESSO
 * @return RETORNA false SE shadow FOR UM VECTOR VAZIO
 * @return RETORNA false SE shadow_user FOR UMA STRING VAZIA
 * @return RETORNA false SE time FALHAR
 * @return RETORNA false SE password FOR UMA STRING VAZIA
 * @return RETORNA false FOR UM USUARIO INVALIDO E NAO TIVER 1 SEPARADOR ":"
 * @return RETORNA false FOR UM USUARIO INVALIDO E NAO TIVER 2 SEPARADORES ":"
 * @return RETORNA false SE O USUARIO NAO FOR ENCONTRADO DENTRO DE shadow
 * @return RETORNA false SE write_file_truncate FALHAR
*/
bool	Shell::passwd_update_shadow(std::vector<std::string> &shadow, const std::string &shadow_user, const std::string &password) {
	if (shadow.empty() || shadow_user.empty() || password.empty()) {
		errno = EINVAL;
		return (false);
	}
	time_t timestamp = time(NULL);
	if (timestamp == -1) return (1);
	size_t separator1 = shadow_user.find(':');
	if (separator1 == std::string::npos) return (false);
	size_t separator2 = shadow_user.find(':', separator1 + 1);
	if (separator2 == std::string::npos) return (false);
	std::string lastchange = std::to_string(timestamp / 86400);
	std::string updated_line = shadow_user.substr(0, separator1 + 1) + password + ":" + lastchange + shadow_user.substr(separator2);
	size_t index = 0;
	while (index < shadow.size() && shadow[index] != shadow_user) index++;
	if (index == shadow.size()) {
		errno = ENOENT;
		return (false);
	}
	std::string content;
	for (size_t i = 0; i < shadow.size(); i++) {
		content += (i == index) ? updated_line : shadow[i];
		if (i + 1 < shadow.size()) content += '\n';
	}
	if (!Sd::write_file_truncate("/etc/shadow", content.c_str())) return (false);
	shadow[index] = updated_line;
	return (true);
}