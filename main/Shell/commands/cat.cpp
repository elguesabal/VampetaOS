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
  |  cat_files                                                                 |
  |  cat_stdin                                                                 |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO cat
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::cat(int argc, char **argv, char **argenv) {
	(void)argenv;
	if (argc > 1) {
		return (this->cat_files(argc, argv));
	} else {
		return (this->cat_stdin());
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR PRINTAR OS ARQUIVOS PASSADOS NO argv
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @return RETORNA 0 SE NAO OUVER ERROS
*/
int	Shell::cat_files(int argc, char **argv) {
	for (int i = 1; argv[i]; i++) {
		std::string path_file = this->path + "/" + argv[i];
		if (!Sd::exist_file(path_file.c_str())) {
			if (Sd::exist_dir(path_file.c_str())) {
				this->printf("cat: %s: Is a directory\n", argv[i]);
			} else {
				this->printf("cat: %s: No such file or directory\n", argv[i]);
			}
			continue;
		}
		std::string content = Sd::read_file(path_file.c_str());
		this->printf("%s\n", content.c_str());
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR PRINTAR A ENTRADA STDIN
 * @return RETORNA 0 SE NAO OUVER ERROS
*/
int	Shell::cat_stdin(void) {
	// LER ENTRADA
	return (0);
}