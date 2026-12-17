/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/man.cpp                                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  man                                                                       |
  |  man_useradd                                                               |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO man
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 CASO O COMANDO DO ARGUMENTO ESTEJA NA LISTA DO MANUAL
 * @return RETORNA 1 CASO O COMANDO DO ARGUMENTO NAO ESTEJA NA LISTA DO MANUAL
*/
int	Shell::man(int argc, char **argv, char **argenv) {
	(void)argenv;
	if (argc < 2) {
		this->printf("What manual page do you want?\n");
		this->printf("For example, try 'man man'.\n");
		return (1);
	}
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "useradd") == 0) {
            this->man_useradd();
        } else {
            this->printf("No manual entry for %s\n", argv[i]);
            return (1);
        }
    }
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO MANUAL DO COMANDO useradd
*/
void	Shell::man_useradd(void) {
	printf(R"(
USERADD(1)

NAME
    useradd - create a new user

SYNOPSIS
    useradd [OPTIONS] LOGIN

DESCRIPTION
    Creates a new user account.

OPTIONS
    -m
        Create the user's home directory.

    -c COMMENT
        Add a comment to the user's account.

EXAMPLES
    useradd -m jose

    useradd -c "José Antonio" jose

    useradd -m -c "José Antonio" jose

)");
}

