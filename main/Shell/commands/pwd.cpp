/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/pwd.cpp                                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  pwd                                                                       |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO pwd
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::pwd(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argv;
	(void)argenv;
	this->printf("%s\n", this->path.c_str()); // DEVERIA LER A VARIAVEL DE AMBIENTE $USER
	return (0);
}