/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/ls.cpp                                                    |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  ls                                                                        |
  |  ls_list_directory                                                         |
  |  ls_list_arguments                                                         |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO ls
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO ls_list_directory FALHAR
 * @return RETORNA -1 CASO ls_list_arguments FALHAR
*/
int	Shell::ls(int argc, char **argv, char **argenv) {
	(void)argenv;
	if (argc == 1) return (this->ls_list_directory());
	return (this->ls_list_arguments(argv));
}

/**
 * @author elguesabal
 * @brief PRINTA O DIRETORIO ATUAL
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO list_dir FALHAR
*/
int	Shell::ls_list_directory(void) {
	std::vector<Sd::DirectoryEntry> entries = Sd::list_dir(this->path.c_str());
	if (errno != 0) {
		this->printf("ls: %s: %s\n", this->path.c_str(), strerror(errno));
		return (1);
	}
	for (size_t i = 0; i < entries.size(); i++) {
		if (entries[i].name == "." || entries[i].name == "..") continue;
		this->printf("%s  ", entries[i].name.c_str());
	}
	this->printf("\n");
	return (0);
}

/**
 * @author elguesabal
 * @brief PRINTA OS DIRETORIOS RECEBIDOS POR ARGUMENTO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO exist_dir FALHAR
 * @return RETORNA -1 CASO list_dir FALHAR
*/
int	Shell::ls_list_arguments(char **argv) {
	int status = 0;
	for (int i = 1; argv && argv[i]; i++) {
		const std::string path = argv[i];
		if (!Sd::exist_dir(path.c_str())) {
			this->printf("ls: cannot access '%s': %s\n", path.c_str(), strerror(errno));
			status = 1;
			continue;
		}
		std::vector<Sd::DirectoryEntry> entries = Sd::list_dir(path.c_str());
		if (errno != 0) {
			this->printf("ls: cannot open directory '%s': %s\n", path.c_str(), strerror(errno));
			status = 1;
			continue;
		}
		this->printf("%s:\n", path.c_str());
		for (size_t j = 0; j < entries.size(); j++) {
			if (entries[j].name == "." || entries[j].name == "..") continue;
			this->printf("%s  ", entries[j].name.c_str());
		}
		this->printf("\n");
	}
	return (status);
}