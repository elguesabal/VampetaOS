/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/echo.cpp                                                  |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  echo                                                                      |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO echo
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::echo(void) {
	bool newline = true;
	size_t start = 0;
	if (!this->command.args.empty() && this->command.args[0] == "-n") {
		newline = false;
		start = 1;
	}
	for (size_t i = start; i < this->command.args.size(); i++) {
		if (i > start) this->printf(" ");
		this->printf("%s", this->command.args[i].c_str());
	}
	if (newline) this->printf("\n");
	return (0);
}