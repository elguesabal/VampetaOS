/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /System/path.cpp                                                          |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  full_path                                                                 |
  |  normalize_path                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "System.hpp"

/**
 * @author elguesabal
 * @brief CRIA UMA STRING COM O PATH COMPLETO PARA SER USADO INTERNAMENTE (INCLUI NO PATH NOME DA UNIDADE E DIRETORIO DO SISTEMA)
 * @param path CAMINHO POSTERIOR DO NOME DA UNIDADE E DIRETORIO DO SISTEMA
 * @return RETORNA UMA STRING COM O PATH COMPLETO
*/
std::string	System::full_path(const char *path) {
	return (std::string(MOUNT_POINT) + DIR_SYSTEM + path);
}

/**
 * @author elguesabal
 * @brief NORMALIZA O PATH RESOLVENDO . E ..
 * @param path CAMINHO A SER RESOLVIDO
 * @return RETORNA UMA STRING COM O PATH RESOLVIDO
 * @return RETORNA UMA STRING VAZIA CASO path SEJA NULL OU \0
*/
std::string	System::normalize_path(const char *path) {
	if (path == NULL || path[0] == '\0') {
		errno = EINVAL;
		return ("");
	}
	std::string input(path);
	std::vector<std::string> parts;
	std::string part;
	std::string result = "/";
	for (size_t i = 0; i <= input.size(); i++) {
		if (i == input.size() || input[i] == '/') {
			if (part == "..") {
				if (!parts.empty()) parts.pop_back();
			} else if (!part.empty() && part != ".") {
				parts.push_back(part);
			}
			part.clear();
		} else {
			part += input[i];
		}
	}
	for (size_t i = 0; i < parts.size(); i++) {
		if (i > 0) result += '/';
		result += parts[i];
	}
	errno = 0;
	return (result);
}