/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/rm.cpp                                                    |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  rm                                                                        |
  |  rm_parse_args                                                             |
  |  rm_resolve_path                                                           |
  |  rm_remove_target                                                          |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO rm
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE rm_parse_args FALHAR
 * @return RETORNA 1 SE rm_resolve_path FALHAR
 * @return RETORNA 1 SE rm_remove_target FALHAR
*/
int	Shell::rm(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argenv;
	bool force = false;
	bool recursive = false;
	bool remove_empty_dir = false;
	bool verbose = false;
	bool error = false;
	std::vector<std::string> operands;
	if (!this->rm_parse_args(argv, force, recursive, remove_empty_dir, verbose, operands)) return (1);
	for (size_t i = 0; i < operands.size(); i++) {
		std::string target;
		if (!this->rm_resolve_path(operands[i], target)) {
			if (errno == EBUSY) {
				this->printf("rm: refusing to remove root directory '/'\n");
			} else {
				this->printf("rm: invalid path '%s'\n", operands[i].c_str());
			}
			error = true;
			continue;
		}
		if (!this->rm_remove_target(target, operands[i], force, recursive, remove_empty_dir, verbose)) error = true;
	}
	return ((error) ? 1 : 0);
}

/**
 * @author elguesabal
 * @brief INTERPRETA OS ARGUMENTOS DO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param force REFERENCIA QUE INDICA SE A FLAG -f FOI INFORMADA
 * @param recursive REFERENCIA QUE INDICA SE A FLAG -r OU -R FOI INFORMADA
 * @param remove_empty_dir REFERENCIA QUE INDICA SE A FLAG -d FOI INFORMADA
 * @param verbose REFERENCIA QUE INDICA SE A FLAG -v FOI INFORMADA
 * @param operands VETOR QUE ARMAZENA OS CAMINHOS RECEBIDOS COMO ARGUMENTOS
 * @return RETORNA true SE OS ARGUMENTOS FOREM VALIDOS
 * @return RETORNA false SE OUVER UMA FLAG INVALIDA
 * @return RETORNA false SE NAO OUVER ARGUMENTOS INDICANDO O PATH
*/
bool	Shell::rm_parse_args(char **argv, bool &force, bool &recursive, bool &remove_empty_dir, bool &verbose, std::vector<std::string> &operands) {
	bool options = true;
	for (int i = 1; argv && argv[i]; i++) {
		std::string arg(argv[i]);
		if (options && arg == "--") {
			options = false;
			continue;
		}
		if (options && arg.size() > 1 && arg[0] == '-') {
			for (size_t j = 1; j < arg.size(); j++) {
				switch (arg[j]) {
					case 'f': force = true; break;
					case 'r':
					case 'R': recursive = true; break;
					case 'd': remove_empty_dir = true; break;
					case 'v': verbose = true; break;
					default:
						this->printf("rm: invalid option -- '%c'\n", arg[j]);
						return (false);
				}
			}
			continue;
		}
		operands.push_back(arg);
	}
	if (operands.empty()) {
		if (force) return (true);
		this->printf("rm: missing operand\n");
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief RESOLVE O PATH E VALIDA ALGUNS CAMINHOS
 * @param operand CAMINHO RECEBIDO COMO ARGUMENTO DO COMANDO
 * @param target REFERENCIA QUE ARMAZENA O CAMINHO ABSOLUTO E NORMALIZADO
 * @return RETORNA true SE O PATH FOR VALIDO
 * @return RETORNA false SE operand FOR UMA STRING VAZIA
 * @return RETORNA false SE O PATH RESOLVIDO FOR UMA STRING VAZIA
 * @return RETORNA false SE O PATH RECEBIDO FOR O DIRETORIO RAIZ DO SISTEMA /
*/
bool	Shell::rm_resolve_path(const std::string &operand, std::string &target) {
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
	if (target == "/") {
		errno = EBUSY;
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief REMOVE O CONTEUDO NO PATH INDICADO
 * @param target CAMINHO ABSOLUTO E NORMALIZADO DO ARQUIVO OU DIRETORIO
 * @param operand CAMINHO ORIGINAL RECEBIDO COMO ARGUMENTO DO COMANDO
 * @param force INDICA SE A FLAG -f ESTA ATIVA, IGNORANDO ARQUIVOS INEXISTENTES
 * @param recursive INDICA SE A FLAG -r OU -R ESTA ATIVA, PERMITINDO REMOCAO RECURSIVA DE DIRETORIOS
 * @param remove_empty_dir INDICA SE A FLAG -d ESTA ATIVA, PERMITINDO REMOCAO DE DIRETORIOS VAZIOS
 * @param verbose INDICA SE A FLAG -v ESTA ATIVA, EXIBINDO INFORMACOES SOBRE AS REMOCOES REALIZADAS
 * @return RETORNA true SE O PATH FOR REMOVIDO COM SUCESSO
 * @return RETORNA false SE PATH NAO FOR ENCONTRADO
 * @return RETORNA false SE delete_dir FALHAR
 * @return RETORNA false SE remove_dir FALHAR
 * @return RETORNA false SE delete_file FALHAR
 * @return RETORNA false SE O PATH NAO APONTAR PARA UM ARQUIVO OU DIRETORIO
*/
bool	Shell::rm_remove_target(const std::string &target, const std::string &operand, bool force, bool recursive, bool remove_empty_dir, bool verbose) {
	struct stat info;
	std::string physical_path = System::full_path(target.c_str());
	if (stat(physical_path.c_str(), &info) == -1) {
		if (force && errno == ENOENT) return (true);
		this->printf("rm: cannot remove '%s': %s\n", operand.c_str(), strerror(errno));
		return (false);
	}
	if (S_ISDIR(info.st_mode)) {
		bool result;
		if (recursive) {
			result = Sd::delete_dir(target.c_str());
		}
		else if (remove_empty_dir) {
			result = Sd::remove_dir(target.c_str());
		} else {
			errno = EISDIR;
			result = false;
		}
		if (!result) {
			this->printf("rm: cannot remove '%s': %s\n", operand.c_str(), strerror(errno));
			return (false);
		}
		if (verbose) this->printf("removed directory '%s'\n", operand.c_str());
		return (true);
	}
	if (S_ISREG(info.st_mode)) {
		if (!Sd::delete_file(target.c_str())) {
			if (force && errno == ENOENT) return (true);
			this->printf("rm: cannot remove '%s': %s\n", operand.c_str(), strerror(errno));
			return (false);
		}
		if (verbose) this->printf("removed '%s'\n", operand.c_str());
		return (true);
	}
	errno = EINVAL;
	this->printf("rm: cannot remove '%s': unsupported file type\n", operand.c_str());
	return (false);
}