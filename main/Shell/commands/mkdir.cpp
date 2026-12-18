/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/mkdir.cpp                                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  mkdir                                                                     |
  |  mkdir_parse_args                                                          |
  |  mkdir_resolve_path                                                        |
  |  mkdir_create_target                                                       |
  |  mkdir_create_parents                                                      |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO mkdir
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE mkdir_parse_args FALHAR
 * @return RETORNA 1 SE mkdir_create_parents FALHAR
 * @return RETORNA 1 SE mkdir_create_target FALHAR
 */
int	Shell::mkdir(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argenv;
	bool parents = false;
	bool error = false;
	std::vector<std::string> operands;
	if (!this->mkdir_parse_args(argv, parents, operands)) return (1);
	for (size_t i = 0; i < operands.size(); i++) {
		std::string target;
		if (!this->mkdir_resolve_path(operands[i], target)) {
			this->printf("mkdir: cannot create directory '%s': %s\n", operands[i].c_str(), strerror(errno));
			error = true;
			continue;
		}
		bool result;
		if (parents) {
			result = this->mkdir_create_parents(target);
		} else {
			result = this->mkdir_create_target(target);
		}
		if (!result) {
			this->printf("mkdir: cannot create directory '%s': %s\n", operands[i].c_str(), strerror(errno));
			error = true;
		}
	}
	return ((error) ? 1 : 0);
}

/**
 * @author elguesabal
 * @brief INTERPRETA OS ARGUMENTOS DO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param parents REFERENCIA QUE INDICA SE A FLAG -p FOI INFORMADA
 * @param operands VETOR QUE ARMAZENA OS CAMINHOS RECEBIDOS
 * @return RETORNA true SE OS ARGUMENTOS FOREM VALIDOS
 * @return RETORNA false SE HOUVER UMA FLAG INVALIDA
 * @return RETORNA false SE NAO HOUVER ARGUMENTOS
 */
bool	Shell::mkdir_parse_args(char **argv, bool &parents, std::vector<std::string> &operands) {
	bool options = true;
	for (int i = 1; argv && argv[i]; i++) {
		std::string arg(argv[i]);
		if (options && arg == "--") {
			options = false;
			continue;
		}
		if (options && arg == "--parents") {
			parents = true;
			continue;
		}
		if (options && arg.size() > 1 && arg[0] == '-') {
			for (size_t j = 1; j < arg.size(); j++) {
				switch (arg[j]) {
					case 'p':
						parents = true;
						break;
					default:
						this->printf("mkdir: invalid option -- '%c'\n", arg[j]);
						return (false);
				}
			}
			continue;
		}
		operands.push_back(arg);
	}
	if (operands.empty()) {
		this->printf("mkdir: missing operand\n");
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief RESOLVE E NORMALIZA O CAMINHO RECEBIDO
 * @param operand CAMINHO ORIGINAL RECEBIDO
 * @param target REFERENCIA QUE ARMAZENA O CAMINHO NORMALIZADO
 * @return RETORNA true SE O CAMINHO FOR VALIDO
 * @return RETORNA false SE operand FOR UMA STRING VAZIA
 * @return RETORNA false SE A NORMALIZACAO FALHAR
 */
bool	Shell::mkdir_resolve_path(const std::string &operand, std::string &target) {
	if (operand.empty()) {
		errno = EINVAL;
		return (false);
	}
	std::string input_path;
	if (operand[0] == '/') {
		input_path = operand;
	} else {
		input_path = this->path;
		if (!input_path.empty() && input_path[input_path.size() - 1] != '/') input_path += '/';
		input_path += operand;
	}
	target = System::normalize_path(input_path.c_str());
	if (target.empty()) {
		errno = EINVAL;
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief CRIA UM UNICO DIRETORIO
 * @param target CAMINHO NORMALIZADO DO DIRETORIO
 * @return RETORNA true SE O DIRETORIO FOR CRIADO
 * @return RETORNA false SE create_dir FALHAR
 */
bool	Shell::mkdir_create_target(const std::string &target) {
	return (Sd::create_dir(target.c_str()));
}

/**
 * @author elguesabal
 * @brief CRIA UM DIRETORIO E TODOS OS SEUS ANCESTRAIS NECESSARIOS
 * @param target CAMINHO NORMALIZADO DO DIRETORIO
 * @return RETORNA true SE TODOS OS DIRETORIOS EXISTIREM OU FOREM CRIADOS
 * @return RETORNA false SE O DIRETORIO DO PATH JA EXISTIR
 * @return RETORNA false SE stat FALHAR
 * @return RETORNA false SE O PARTE DO MEIO DO PATH APONTAR PARA UM CAMINHO QUE EXISTA E NAO SEJA UM DIRETORIO
 * @return RETORNA false SE A ULTIMA PARTE DO PATH EXISTIR E NAO FOR UM DIRETORIO
 */
bool	Shell::mkdir_create_parents(const std::string &target) {
	std::string current;
	size_t position = 0;
	if (target[0] == '/') {
		current = "/";
		position = 1;
	}
	while (position < target.size()) {
		size_t separator = target.find('/', position);
		std::string component;
		if (separator == std::string::npos) {
			component = target.substr(position);
			position = target.size();
		} else {
			component = target.substr(position, separator - position);
			position = separator + 1;
		}
		if (component.empty()) continue;
		if (current != "/" && !current.empty()) current += '/';
		current += component;
		if (Sd::create_dir(current.c_str())) continue;
		int create_error = errno;
		if (create_error != EEXIST) {
			errno = create_error;
			return (false);
		}
		struct stat info;
		std::string physical_path = System::full_path(current.c_str());
		if (stat(physical_path.c_str(), &info) == -1) return (false);
		if (!S_ISDIR(info.st_mode)) {
			if (position < target.size()) {
				errno = ENOTDIR;
			} else {
				errno = EEXIST;
			}
			return (false);
		}
	}
	return (true);
}