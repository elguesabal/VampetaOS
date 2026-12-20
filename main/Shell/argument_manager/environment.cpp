/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/environment.cpp                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  get_environments                                                          |
  |  environment                                                               |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO QUE BUSCA AS VARIAVEIS DE MEMORIA E RETORNA UM VECTOR DE PONTEIROS DE CHAR JA COM A MEMORIA CORRETA ALOCADA
 * @return RETORNA UM VECTOR DE PONTEIRO DE CHAR CONTENDO AS VARIAVEIS DE AMBIENTE
 * @return RETORNA UM VECTOR DE PONTEIRO DE CHAR VAZIO CASO FALHE A ALOCACAO DE MEMORIA
*/
// std::vector<char *>	Shell::get_environments(void) { // EM DESUSO
// 	std::vector<char *> argenv;
// 	for (int i = 0; i < this->environment.size(); i++) {
// 		char *env = new (std::nothrow) char[this->environment[i].size() + 1];
// 		if (env == NULL) {
// 			for (int j = 0; j < argenv.size(); j++) delete[] argenv[j];
// 			return (std::vector<char *>());
// 		}
// 		memcpy(env, this->environment[i].c_str(), this->environment[i].size() + 1);
// 		argenv.push_back(env);
// 	}
// 	return (argenv);
// }