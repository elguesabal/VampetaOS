/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/cd.cpp                                                    |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  cd                                                                        |
  |  cd_change_directory                                                       |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO cd
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO EXISTA MAIS DE UM ARGUMENTO NO COMANDO
 * @return RETORNA -1 CASO cd_change_directory FALHAR
*/
int	Shell::cd(void) {
	if (this->command.args.size() > 1) {
		this->printf("cd: too many arguments\n");
		return (1);
	}
	std::string path;
	if (this->command.args.empty()) {
		path = "/home/" + this->user;
	} else {
		path = this->command.args[0];
	}
	return (this->cd_change_directory(path));
}

/**
 * @author elguesabal
 * @brief MUDA O DIRETORIO ATUAL
 * @param path CAMINHO DO NOVO DIRETORIO
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA -1 CASO path ESTEJA VAZIO
 * @return RETORNA -1 CASO O DIRETORIO NAO SEJA ENCONTRADO
*/
int	Shell::cd_change_directory(const std::string &path) {
	if (path.empty()) {
		this->printf("cd: invalid path\n");
		return (1);
	}
	std::string target;
	if (path[0] == '/') {
		target = path;
	} else {
		target = this->path;
		if (target.empty() || target[target.size() - 1] != '/') target += '/';
		target += path;
	}
	std::vector<std::string> directories;
	std::string directory;
	for (size_t i = 0; i <= target.size(); i++) {
		if (i == target.size() || target[i] == '/') {
			if (directory == "..") {
				if (!directories.empty()) directories.pop_back();
			} else if (!directory.empty() && directory != ".") {
				directories.push_back(directory);
			}
			directory.clear();
		} else {
			directory += target[i];
		}
	}
	target.clear();
	for (size_t i = 0; i < directories.size(); i++) {
		target += "/";
		target += directories[i];
	}
	if (target.empty()) target = "/";
	if (!Sd::exist_dir(target.c_str())) {
		this->printf("cd: %s: No such directory\n", path.c_str());
		return (1);
	}
	this->path = target;
	return (0);
}