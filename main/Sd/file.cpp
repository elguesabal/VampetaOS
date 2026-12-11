/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Sd/file.cpp                                                              |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  exist_file                                                                |
  |  size_file                                                                 |
  |  create_file                                                               |
  |  create_file                                                               |
  |  copy_file                                                                 |
  |  open_file_truncate                                                        |
  |  open_file_append                                                          |
  |  write_file_truncate                                                       |
  |  write_file_append                                                         |
  |  read_file                                                                 |
  |  read_file                                                                 |
  |  read_file_lines                                                           |
  |  delete_file                                                               |
  |  check_file                                                                |
  |  check_file                                                                |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "Sd.hpp"

/**
 * @author elguesabal
 * @brief VERIFICA SE O ARQUIVO EXISTE
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @return RETORNA true CASO O ARQUIVO EXISTA
 * @return RETORNA false CASO O SEJA UM DIRETORIO
 * @return RETORNA false CASO NAO EXISTA
*/
bool	Sd::exist_file(const char *path) {
	struct stat info;
	if (stat(System::full_path(path).c_str(), &info) == -1) return (false);
	if (!S_ISREG(info.st_mode)) {
		errno = 0;
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief CONSULTA O TAMANHO DO ARQUIVO
 * @param path CAMINHO QUE DESEJA DO ARQUIVO
 * @return RETORNA UM VALOR POSITIVO COM O TAMANHO EM BYTES
 * @return RETORNA -1 CASO A FUNCAO stat RETORNE GERE UM ERRO
 * @return RETORNA -1 CASO path NAO APONTE PARA UM ARQUIVO
*/
off_t	Sd::size_file(const char *path) {
	struct stat info;
	if (stat(System::full_path(path).c_str(), &info) == -1) return (-1);
	if (!S_ISREG(info.st_mode)) return (-1);
	return (info.st_size);
}

/**
 * @author elguesabal
 * @brief CRIA UM ARQUIVO VAZIO
 * @param path CAMINHO QUE DESEJA CRIAR O ARQUIVO
 * @return RETORNA true CASO O ARQUIVO SEJA CRIADO
 * @return RETORNA false CASO A FUNCAO open RETORNE GERE UM ERRO
 * @return RETORNA false CASO JA EXISTA ALGO COM MESMO NOME
 * @return RETORNA false CASO O ARQUIVO NAO SEJA CRIADO
*/
bool	Sd::create_file(const char *path) {
	int fd = open(System::full_path(path).c_str(), O_WRONLY | O_CREAT | O_EXCL, 0666);
	if (fd == -1) return (false);
	close(fd);
	return (true);
}

/**
 * @author elguesabal
 * @brief CRIA UM ARQUIVO VAZIO E ADICIONA VALOR
 * @param path CAMINHO QUE DESEJA CRIAR O ARQUIVO
 * @param content VALOR QUE VAI SER ADICIONADO AO ARQUIVO
 * @return RETORNA true CASO O ARQUIVO SEJA CRIADO
 * @return RETORNA false CASO O ARGUMENTO content SEJA NULL
 * @return RETORNA false CASO A FUNCAO open RETORNE GERE UM ERRO
 * @return RETORNA false CASO A FUNCAO write RETORNE GERE UM ERRO
 * @return RETORNA false CASO A FUNCAO write ESCREVA MENOS BYTES DO ENVIADO
*/
bool	Sd::create_file(const char *path, const char *content) {
	if (content == NULL) {
		errno = EINVAL;
		return (false);
	}
	int fd = open(System::full_path(path).c_str(), O_WRONLY | O_CREAT | O_EXCL, 0666);
	if (fd == -1) return (false);
	size_t size = strlen(content);
	ssize_t bytes = write(fd, content, size);
	if (bytes == -1) {
		close(fd);
		return (false);
	}
	if ((size_t)bytes != size) {
		close(fd);
		errno = EIO;
		return (false);
	}
	close(fd);
	return (true);
}

/**
 * @author elguesabal
 * @brief COPIA O CONTEUDO DE UM ARQUIVO PARA OUTRO
 * @param source CAMINHO DO ARQUIVO DE ORIGEM
 * @param destination CAMINHO DO ARQUIVO DE DESTINO
 * @return RETORNA true CASO O ARQUIVO SEJA COPIADO COM SUCESSO
 * @return RETORNA false CASO ALGUM DOS ARGUMENTOS SEJA NULL
 * @return RETORNA false CASO source E destination SEJAM IGUAIS
 * @return RETORNA false CASO A ORIGEM NAO EXISTA OU NAO SEJA UM ARQUIVO
 * @return RETORNA false CASO O DESTINO JA EXISTA
 * @return RETORNA false CASO open FALHE EM ABRIR source
 * @return RETORNA false CASO open FALHE EM ABRIR destination
 * @return RETORNA false CASO OCORRA ALGUM ERRO DE ESCRITA EM destination
 * @return RETORNA false CASO read FALHE EM LER source
 * @return RETORNA false CASO close FALHE EM FECHAR destination
*/
bool	Sd::copy_file(const char *source, const char *destination) {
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
	if (!Sd::exist_file(source)) {
		errno = ENOENT;
		return (false);
	}
	if (Sd::exist_file(destination) || Sd::exist_dir(destination)) {
		errno = EEXIST;
		return (false);
	}
	int fd_src = open(src.c_str(), O_RDONLY);
	if (fd_src == -1) return (false);
	int fd_dst = open(dst.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (fd_dst == -1) {
		close(fd_src);
		return (false);
	}
	char buffer[512];
	ssize_t bytes_read;
	while ((bytes_read = read(fd_src, buffer, sizeof(buffer))) > 0) {
		ssize_t total_written = 0;
		while (total_written < bytes_read) {
			ssize_t bytes_written = write(fd_dst, buffer + total_written, bytes_read - total_written);
			if (bytes_written <= 0) {
				if (bytes_written == 0) errno = EIO;
				close(fd_src);
				close(fd_dst);
				return (false);
			}
			total_written += bytes_written;
		}
	}
	if (bytes_read == -1) {
		close(fd_src);
		close(fd_dst);
		return (false);
	}
	close(fd_src);
	if (close(fd_dst) == -1) return (false);
	return (true);
}

/**
 * @author elguesabal
 * @brief ABRE UM ARQUIVO COM PERMISSOES DE LEITURA E ESCRITA E CASO NAO EXISTA CRIA O ARQUIVO (TRUNCA O ARQUIVO COM O NOVO CONTEUDO CASO O ARQUIVO JA EXISTA)
 * @param path CAMINHO QUE DESEJA CRIAR O ARQUIVO
 * @return RETORNA fd CASO O ARQUIVO SEJA ABERTO COM SUCESSO
 * @return RETORNA -1 CASO A FUNCAO open FALHE -1
*/
int	Sd::open_file_truncate(const char *path) {
	return (open(System::full_path(path).c_str(), O_CREAT | O_RDWR | O_TRUNC, 0666));
}

/**
 * @author elguesabal
 * @brief ABRE UM ARQUIVO COM PERMISSOES DE LEITURA E ESCRITA E CASO NAO EXISTA CRIA O ARQUIVO (ADICIONAO O NOVO CONTEUDO AO FINAL DO ARQUIVO CASO O ARQUIVO JA EXISTA)
 * @param path CAMINHO QUE DESEJA CRIAR O ARQUIVO
 * @return RETORNA fd CASO O ARQUIVO SEJA ABERTO COM SUCESSO
 * @return RETORNA -1 CASO A FUNCAO open FALHE -1
*/
int	Sd::open_file_append(const char *path) {
	return (open(System::full_path(path).c_str(), O_CREAT | O_RDWR | O_APPEND, 0666));
}

/**
 * @author elguesabal
 * @brief SOBRESCREVE TODO O CONTEUDO DO ARQUIVO COM O VALOR INFORMADO
 * @param path CAMINHO QUE DESEJA ESCREVER NO ARQUIVO
 * @param content VALOR QUE VAI SER ESCRITO NO ARQUIVO
 * @return RETORNA true CASO O ARQUIVO SEJA ESCRITO CORRETAMENTE
 * @return RETORNA false CASO O ARGUMENTO content SEJA NULL
 * @return RETORNA false CASO A FUNCAO open RETORNE GERE UM ERRO
 * @return RETORNA false CASO A FUNCAO write RETORNE GERE UM ERRO
 * @return RETORNA false CASO A FUNCAO write ESCREVA MENOS BYTES DO ENVIADO
*/
bool	Sd::write_file_truncate(const char *path, const char *content) {
	if (content == NULL) {
		errno = EINVAL;
		return (false);
	}
	int fd = open(System::full_path(path).c_str(), O_WRONLY | O_TRUNC);
	if (fd == -1) return (false);
	size_t size = strlen(content);
	ssize_t bytes = write(fd, content, size);
	if (bytes == -1) {
		close(fd);
		return (false);
	}
	if ((size_t)bytes != size) {
		close(fd);
		errno = EIO;
		return (false);
	}
	close(fd);
	return (true);
}

/**
 * @author elguesabal
 * @brief ESCREVE AO FINAL DO ARQUIVO
 * @param path CAMINHO QUE DESEJA ESCREVER NO ARQUIVO
 * @param content VALOR QUE VAI SER ADICIONADO AO FINAL DO ARQUIVO
 * @return RETORNA true CASO O ARQUIVO SEJA ESCRITO CORRETAMENTE
 * @return RETORNA false CASO O ARGUMENTO content SEJA NULL
 * @return RETORNA false CASO A FUNCAO open FALHE
 * @return RETORNA false CASO A FUNCAO write FALHE
 * @return RETORNA false CASO A FUNCAO write ESCREVA MENOS BYTES DO ENVIADO
*/
bool	Sd::write_file_append(const char *path, const char *content) {
	if (content == NULL) {
		errno = EINVAL;
		return (false);
	}
	int fd = open(System::full_path(path).c_str(), O_WRONLY | O_APPEND);
	if (fd == -1) return (false);
	size_t size = strlen(content);
	ssize_t bytes = write(fd, content, size);
	if (bytes == -1) {
		close(fd);
		return (false);
	}
	if ((size_t)bytes != size) {
		close(fd);
		errno = EIO;
		return (false);
	}
	close(fd);
	return (true);
}

/**
 * @author elguesabal
 * @brief LE UM ARQUIVO E ARMAZENA ELE DENTRO DE content
 * @param path CAMINHO QUE DESEJA LER O ARQUIVO
 * @param content REFERENCIA QUE VAI ARMAZENAR O CONTEUDO DO ARQUIVO
 * @return RETORNA true CASO O ARQUIVO SEJA LIDO CORRETAMENTE
 * @return RETORNA false CASO A FUNCAO open RETORNE GERE UM ERRO
 * @return RETORNA false CASO A FUNCAO read RETORNE GERE UM ERRO
*/
bool	Sd::read_file(const char *path, std::string &content) {
	int fd = open(System::full_path(path).c_str(), O_RDONLY);
	if (fd == -1) return (false);
	char buffer[128];
	ssize_t bytes;
	content.clear();
	while ((bytes = read(fd, buffer, sizeof(buffer))) > 0) content.append(buffer, bytes);
	close(fd);
	if (bytes == -1) return (false);
	return (true);
}

/**
 * @author elguesabal
 * @brief LE UM ARQUIVO E RETORNA O CONTEUDO
 * @param path CAMINHO QUE DESEJA LER O ARQUIVO
 * @return RETORNA UMA STRING CONTENDO O CONTEUDO DO ARQUIVO
 * @return RETORNA UMA STRING VAZIA SE read_file FALHAR
*/
std::string	Sd::read_file(const char *path) {
	std::string content;
	if (!Sd::read_file(path, content)) return ("");
	return (content);
}

/**
 * @author elguesabal
 * @brief LE UM ARQUIVO E RETORNA O CONTEUDO
 * @param path CAMINHO QUE DESEJA LER O ARQUIVO
 * @return RETORNA UM VECTOR CONTENDO UMA LINHA EM CADA POSICAO
 * @return RETORNA UM VECTOR VAZIO SE read_file FALHAR
*/
std::vector<std::string>	Sd::read_file_lines(const char *path) {
	std::string content = Sd::read_file(path);
	std::vector<std::string> lines;
	if (content.empty()) return (lines);
	size_t start = 0;
	size_t end;
	while ((end = content.find('\n', start)) != std::string::npos) {
		lines.push_back(content.substr(start, end - start));
		start = end + 1;
	}
	if (start <= content.size()) lines.push_back(content.substr(start));
	return (lines);
}

/**
 * @author elguesabal
 * @brief APAGA UM ARQUIVO COM BASE NO path
 * @param path CAMINHO DO ARQUIVO QUE DESEJA EXCLUIR
 * @return RETORNA true EM CASO DE SUCESSO
 * @return RETORNA false CASO A FUNCAO unlink RETORNE GERE UM ERRO
*/
bool	Sd::delete_file(const char *path) {
	return (unlink(System::full_path(path).c_str()) == 0);
}

/**
 * @author elguesabal
 * @brief VERIFICA SE O ARQUIVO EXISTE E TENTA CRIAR CASO NAO EXISTA (UTIL PARA VERIFICACAO DE INICIALIZACAO)
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @return RETORNA true CASO O ARQUIVO EXISTA OU SEJA CRIADO COM SUCESSO
 * @return RETORNA false CASO O EXISTA UM DIRETORIO
 * @return RETORNA false CASO create_file FALHE
*/
bool	Sd::check_file(const char *path) {
	if (Sd::exist_file(path)) return (true);
	if (Sd::exist_dir(path)) {
		printf("%s must be a file\n", path);
		return (false);
	}
	if (!Sd::create_file(path)) {
		printf("Create file %s: %s\n", path, strerror(errno));
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief VERIFICA SE O ARQUIVO EXISTE E TENTA CRIAR CASO NAO EXISTA E ADICIONA UM CONTEUDO (UTIL PARA VERIFICACAO DE INICIALIZACAO)
 * @param path CAMINHO RECEBIDO PARA CONSULTA
 * @param text TEXTO QUE SERA ESCRITO NO NOVO ARQUIVO
 * @return RETORNA true CASO O ARQUIVO EXISTA OU SEJA CRIADO COM SUCESSO
 * @return RETORNA false CASO O EXISTA UM DIRETORIO
 * @return RETORNA false CASO create_file FALHE
*/
bool	Sd::check_file(const char *path, const char *text) {
	if (Sd::exist_file(path)) return (true);
	if (Sd::exist_dir(path)) {
		printf("%s must be a file\n", path);
		return (false);
	}
	if (!Sd::create_file(path, text)) {
		printf("Create file %s: %s\n", path, strerror(errno));
		return (false);
	}
	return (true);
}