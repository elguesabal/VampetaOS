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
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO ls_list_directory FALHAR
 * @return RETORNA -1 CASO ls_list_arguments FALHAR
*/
int	Shell::ls(void) {
	if (this->command.args.empty()) return (Shell::ls_list_directory());
	return (Shell::ls_list_arguments());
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
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO exist_dir FALHAR
 * @return RETORNA -1 CASO list_dir FALHAR
*/
int	Shell::ls_list_arguments(void) {
	int status = 0;
	for (size_t i = 0; i < this->command.args.size(); i++) {
		const std::string &path = this->command.args[i];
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