/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/variable_declaration.cpp                                  |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  variable_declaration                                                      |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR DECLARAR UMA VARIAVEL
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::variable_declaration(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argenv;
	for (int i = 0; argv[i]; i++) {
		Variable variable = this->parse_variable(argv[i]);
		if (!variable.name.empty()) this->update_environment(variable.name, variable.value);
	}
	return (0);
}