/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Sd/directory.cpp                                                         |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  exist_dir                                                                 |
  |  create_dir                                                                |
  |  list_dir                                                                  |
  |  copy_dir                                                                  |
  |  remove_dir                                                                |
  |  delete_dir                                                                |
  |  check_directory                                                           |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "Sd.hpp"

/**
 * @author elguesabal
 * @brief VERIFICA SE O DIRETORIO EXISTE
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @return RETORNA true CASO O DIRETORIO EXISTA
 * @return RETORNA false CASO O SEJA UM ARQUIVO
 * @return RETORNA false CASO NAO EXISTA
*/
bool	Sd::exist_dir(const char *path) {
	struct stat info;
	if (stat(System::full_path(path).c_str(), &info) == -1) return (false);
	if (!S_ISDIR(info.st_mode)) {
		errno = 0;
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief CRIA UM DIRETORIO
 * @param path CAMINHO QUE DESEJA CRIAR O DIRETORIO
 * @return RETORNA true CASO O DIRETORIO SEJA CRIADO
 * @return RETORNA false EM CASO DE FALHA
*/
bool	Sd::create_dir(const char *path) {
	return (mkdir(System::full_path(path).c_str(), 0777) == 0);
}

/**
 * @author elguesabal
 * @brief LISTA OS DIRETORIOS NO path RECEBIDO
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @return RETORNA UMA LISTA DO STRUCT Sd::DirectoryEntry CONTENDO OS NOMES E IDENTIFICANDO DIRETORIOS E ARQUIVOS EM CASO DE SUCESSO E SALVA 0 EM errno
 * @return RETORNA UMA LISTA DO STRUCT Sd::DirectoryEntry VAZIA EM CASO DE opendir GERAR UM ERRO
 * @return RETORNA UMA LISTA DO STRUCT Sd::DirectoryEntry VAZIA EM CASO DE readdir GERAR UM ERRO
*/
std::vector<Sd::DirectoryEntry>	Sd::list_dir(const char *path) {
	DIR *dir = opendir(System::full_path(path).c_str());
	if (dir == NULL) return (std::vector<Sd::DirectoryEntry>());
	struct dirent *entry;
	std::vector<Sd::DirectoryEntry> entries;
	errno = 0;
	while ((entry = readdir(dir)) != NULL) {
		Sd::DirectoryEntry	item;
		item.name = entry->d_name;
		item.isDirectory = (entry->d_type == DT_DIR);
		entries.push_back(item);
	}
	closedir(dir);
	if (errno != 0) return (std::vector<Sd::DirectoryEntry>());
	return (entries);
}

/**
 * @author elguesabal
 * @brief COPIA UM DIRETORIO E TODO O SEU CONTEUDO RECURSIVAMENTE
 * @param source CAMINHO DO DIRETORIO DE ORIGEM
 * @param destination CAMINHO DO DIRETORIO DE DESTINO
 * @return RETORNA true CASO O DIRETORIO SEJA COPIADO COM SUCESSO
 * @return RETORNA false CASO ALGUM DOS ARGUMENTOS SEJA NULL
 * @return RETORNA false CASO source E destination SEJAM IGUAIS
 * @return RETORNA false CASO A ORIGEM NAO EXISTA OU NAO SEJA UM DIRETORIO
 * @return RETORNA false CASO O DESTINO JA EXISTA
 * @return RETORNA false CASO create_dir FALHE
 * @return RETORNA false CASO list_dir FALHE
 * @return RETORNA false CASO ALGUMA OPERACAO DE COPIA FALHE
*/
bool	Sd::copy_dir(const char *source, const char *destination) {
	if (source == NULL || destination == NULL) {
		errno = EINVAL;
		return (false);
	}
	std::string src = System::full_path(source);
	std::string dst = System::full_path(destination);
	if (src == dst) {
		errno = EINVAL;
		return (false);
	}
	if (!Sd::exist_dir(source)) {
		errno = ENOTDIR;
		return (false);
	}
	if (Sd::exist_file(destination) || Sd::exist_dir(destination)) {
		errno = EEXIST;
		return (false);
	}
	if (!Sd::create_dir(destination)) return (false);
	std::vector<Sd::DirectoryEntry> entries = Sd::list_dir(source);
	if (errno != 0) return (false);
	for (size_t i = 0; i < entries.size(); i++) {
		if (entries[i].name == "." || entries[i].name == "..") continue;
		std::string src_path = source;
		std::string dst_path = destination;
		if (src_path[src_path.size() - 1] != '/') src_path += '/';
		if (dst_path[dst_path.size() - 1] != '/') dst_path += '/';
		src_path += entries[i].name;
		dst_path += entries[i].name;
		if (Sd::exist_dir(src_path.c_str())) {
			if (!Sd::copy_dir(src_path.c_str(), dst_path.c_str())) return (false);
		} else if (Sd::exist_file(src_path.c_str())) {
			if (!Sd::copy_file(src_path.c_str(), dst_path.c_str())) return (false);
		} else {
			errno = EINVAL;
			return (false);
		}
	}
	return (true);
}
// bool	Sd::copy_dir(const char *source, const char *destination) {
// 	if (source == NULL || destination == NULL) {
// 		errno = EINVAL;
// 		return (false);
// 	}

// 	std::string src = System::full_path(source);
// 	std::string dst = System::full_path(destination);
// 	if (src == dst) {
// 		errno = EINVAL;
// 		return (false);
// 	}
// 	if (!Sd::exist_dir(source)) {
// 		errno = ENOTDIR;
// 		return (false);
// 	}
// 	if (Sd::exist_file(destination) || Sd::exist_dir(destination)) {
// 		errno = EEXIST;
// 		return (false);
// 	}
// 	if (!Sd::create_dir(destination)) return (false);

// 	std::vector<Sd::DirectoryEntry> entries = Sd::list_dir(source);
// 	if (errno != 0) return (false);

// 	for (size_t i = 0; i < entries.size(); i++) {
// 		if (entries[i].name == "." || entries[i].name == "..") continue;

// 		std::string src_path = source;
// 		std::string dst_path = destination;

// 		if (!src_path.empty() && src_path[src_path.size() - 1] != '/') src_path += '/';
// 		if (!dst_path.empty() && dst_path[dst_path.size() - 1] != '/') dst_path += '/';

// 		src_path += entries[i].name;
// 		dst_path += entries[i].name;

// 		if (Sd::exist_dir(src_path.c_str())) {
// 			if (!Sd::copy_dir(src_path.c_str(), dst_path.c_str())) return (false);
// 		} else if (Sd::exist_file(src_path.c_str())) {
// 			if (!Sd::copy_file(src_path.c_str(), dst_path.c_str())) return (false);
// 		} else {
// 			errno = EINVAL;
// 			return (false);
// 		}
// 	}
// 	return (true);
// }


/**
 * @author elguesabal
 * @brief REMOVE UM DIRETORIO
 * @param path CAMINHO DO DIRETORIO QUE DESEJA EXCLUIR
 * @return RETORNA true CASO O DIRETORIO SEJA EXCLUIDO
 * @return RETORNA false EM CASO DE FALHA
*/
bool	Sd::remove_dir(const char *path) {
	return (rmdir(System::full_path(path).c_str()) == 0);
}

/**
 * @author elguesabal
 * @brief REMOVE UM DIRETORIO E TUDO QUE OUVER DENTRO
 * @param path CAMINHO DO DIRETORIO QUE DESEJA EXCLUIR
 * @return RETORNA true CASO O DIRETORIO SEJA EXCLUIDO
 * @return RETORNA false CASO A O METODO list_dir GERE UM ERRO
 * @return RETORNA false CASO A O METODO delete_dir GERE UM ERRO
 * @return RETORNA false CASO A O METODO delete_file GERE UM ERRO
 * @return RETORNA false CASO A O METODO remove_dir GERE UM ERRO
*/
bool	Sd::delete_dir(const char *path) {
	std::vector<Sd::DirectoryEntry> entries = Sd::list_dir(path);
	if (errno != 0) return (false);
	for (size_t i = 0; i < entries.size(); i++) {
		if (entries[i].name == "." || entries[i].name == "..") continue;
		std::string entry_path = std::string(path);
		if (!entry_path.empty() && entry_path[entry_path.size() - 1] != '/') entry_path += '/';
		entry_path += entries[i].name;
		if (entries[i].isDirectory) {
			if (!Sd::delete_dir(entry_path.c_str())) return (false);
		} else {
			if (!Sd::delete_file(entry_path.c_str())) return (false);
		}
	}
	return (Sd::remove_dir(path));
}

/**
 * @author elguesabal
 * @brief VERIFICA SE O DIRETORIO EXISTE E TENTA CRIAR CASO NAO EXISTA (UTIL PARA VERIFICACAO DE INICIALIZACAO)
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @return RETORNA true CASO O DIRETORIO EXISTA OU SEJA CRIADO COM SUCESSO
 * @return RETORNA false CASO O EXISTA UM ARQUIVO
 * @return RETORNA false CASO create_dir FALHE
*/
bool	Sd::check_directory(const char *path) {
	if (Sd::exist_dir(path)) return (true);
	if (Sd::exist_file(path)) {
		printf("%s must be a directory\n", path);
		return (false);
	}
	if (!Sd::create_dir(path)) {
		printf("Create directory %s: %s\n", path, strerror(errno));
		return (false);
	}
	return (true);
}