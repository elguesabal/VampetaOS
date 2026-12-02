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
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO man
 * @return RETORNA 0 CASO O COMANDO DO ARGUMENTO ESTEJA NA LISTA DO MANUAL
 * @return RETORNA 1 CASO O COMANDO DO ARGUMENTO NAO ESTEJA NA LISTA DO MANUAL
*/
int	Shell::man(void) {
	if (this->command.args[0] == "useradd") this->man_useradd();
	else {
		this->printf("No manual entry for %s\n", this->command.args[0].c_str());
		return (1);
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

