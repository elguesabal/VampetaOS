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
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::echo(int argc, char **argv, char **argenv) {
	(void)argenv;
	bool newline = true;
	int start = 1;
	if (argc > 1 && strcmp(argv[1], "-n") == 0) {
		newline = false;
		start = 2;
	}
	for (int i = start; i < argc; i++) {
		if (i > start) this->printf(" ");
		this->printf("%s", argv[i]);
	}
	if (newline) this->printf("\n");
	return (0);
}