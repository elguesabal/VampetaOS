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
	this->printf("Changing password for %s.\n", this->user);
	if (true) { // USUARIO COM SENHA
		std::string current_password = this->readline("Current password: ");
		std::string new_password = this->readline("New password: ");
	} else { // USUARIO SEM SENHA
		std::string password = this->readline("");
		std::string confirm_password = this->readline("");
	}
	return (0);
}