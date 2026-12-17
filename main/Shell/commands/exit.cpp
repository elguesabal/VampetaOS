/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/exit.cpp                                                  |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  exit                                                                      |
  |  is_number                                                                 |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO exit
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS E SEM ARGUMENTOS NO COMANDO
 * @return RETORNA argv[1] SE O COMANDO TIVER UM ARGUMENTO DE STATUS DE SAIDA
 * @return RETORNA 1 SE argv CONTER MAIS DE UM ARGUMENTO
 * @return RETORNA 2 SE argv[1] NAO FOR UM NUMERO DENTRO DO RANGE CORRETO
*/
int	Shell::exit(int argc, char **argv, char **argenv) {
	(void)argenv;
	if (argc > 2) {
		this->printf("exit: too many arguments\n");
		return (1);
	}
	if (argc == 2 && !this->is_number(argv[1])) {
		this->printf("exit: %s: numeric argument required\n", argv[1]);
		this->logged_in = false;
		return (2);
	}
	int status = 0;
	if (argc == 2) {
		char *end;
		status = std::strtol(argv[1], &end, 10) % 256;
		if (status < 0) status += 256;
	}
	this->printf("Exit VampetaOS\n");
	this->logged_in = false;
	return (status);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL VERIFICAR SE argv[1] E UM NUMERO
 * @param str argv[1] DO COMANDO
 * @return RETORNA true SE FOR UM NUMERO
 * @return RETORNA false SE str ESTIVER VAZIO
 * @return RETORNA false SE NAO FOR UM NUMERO
*/
bool	Shell::is_number(const std::string &str) {
    if (str.empty()) return (false);
    char *end;
    errno = 0;
    std::strtol(str.c_str(), &end, 10);
    return (errno != ERANGE && end != str.c_str() && *end == '\0');
}