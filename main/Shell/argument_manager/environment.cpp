/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/environment.cpp                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  exist_variable                                                            |
  |  find_variable                                                             |
  |                                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS)
 * @return RETORNA true SE ENCONTRAR A VARIAVEL DE AMBIENTE
 * @return RETORNA false SE NAO ENCONTRAR A VARIAVEL DE AMBIENTE
*/
bool  Shell::exist_variable(const std::string &name) {
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (name == this->environment[i].name) return (true);
	}
	return (false);
}

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS) E RETORNA O SEU ENDERECO DE MEMORIA
 * @return RETORNA ENDERECO DE MEMORIA DA VARIAVEL SE ENCONTRAR A VARIAVEL DE AMBIENTE
 * @return RETORNA NULL SE NAO ENCONTRAR A VARIAVEL DE AMBIENTE
*/
Variable	*Shell::find_variable(const std::string &name) {
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (this->environment[i].name == name) return (&this->environment[i]);
	}
	return (NULL);
}


// PQ NAO CRIAR UM METODO Q ADICIONA OU ATUALIZA???