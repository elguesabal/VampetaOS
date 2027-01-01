/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/greather_than.cpp                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  greather_than                                                             |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief PROCURA UM OPERADOR > VALIDO
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
 * @return RETORNA true SE EXISTIR UM DIRECIONADOR >
 * @return RETORNA false SE NAO EXISTIR UM DIRECIONADOR >
*/
bool	Shell::search_greather_than(char **argv) {
	for (int i = 0; argv[i]; i++) {
		for (int j = 0; argv[i][j]; j++) {
			if (argv[i][j] == '>') return (true);
		}
	}
	return (false);
}

// /**
//  * @author elguesabal
//  * @brief RODA O COMANDO REDIRECIONANDO A SAIDA INTERPRETANDO O OPERADOR >
//  * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
//  * @return RETORNA return_code QUE REPRESENTA O STATUS CODE DE SAIDA DO COMANDO
// */
// int	Shell::greather_than(char **argv) {
// 	int return_code = 0;
// 	std::string new_input;
// 	int i = 0;
// 	while (argv[i]) {
// 		if (argv[i][0] == '>' && argv[i][1] == '\0') break;
// 		if (i != 0) new_input += " ";
// 		new_input += argv[i];
// 		i++;
// 	}
// 	int fd = Sd::open_file_truncate(((this->path + "/" + argv[i + 1]).c_str()));
// 	if (fd == -1) {
// 		return_code = 1;
// 	} else {
// 		this->fd_output = fd;
// 		return_code = run_input(new_input);
// 		this->fd_output = this->fd;
// 		close(fd);
// 	}
// }

int	Shell::init_greather_than(char **argv) { // TA TUDO BUGADO
	int i = 0;
	while (argv[i] && strcmp(argv[i], ">") == 0) i++;
	int fd = Sd::open_file_truncate((this->path + "/" + argv[i + 1]).c_str());
	this->fd_output = fd;
	if (fd == -1) return (1);
	return (0);
}

int	Shell::finish_greather_than(char **argv) {
	close(this->fd_output);
	this->fd_output = this->fd;
	return (0);
}



	// int fd = Sd::open_file_append("/test.text");
	// if (fd == -1) {
	// 	::printf("deu erro\n");
	// 	return;
	// }
	// this->fd_output = fd;
	// this->printf("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	// close(fd);
	// this->fd_output = this->fd;

	// this->printf("%d\n", this->return_code);