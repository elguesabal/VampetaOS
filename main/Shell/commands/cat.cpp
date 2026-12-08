/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/cat.cpp                                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  cat                                                                       |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO cat
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::cat(void) {
	std::string content;
	if (Sd::read_file((this->path + "/" + this->command.args[0]).c_str(), content)) this->printf("%s\n", content.c_str());
	return (0);
}