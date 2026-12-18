/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/rmdir.cpp                                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  rmdir                                                                     |
  |  rmdir_parse_args                                                          |
  |  rmdir_resolve_path                                                        |
  |  rmdir_remove_target                                                       |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO rmdir
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE rmdir_parse_args FALHAR
 * @return RETORNA 1 SE rmdir_resolve_path FALHAR
 * @return RETORNA 1 SE rmdir_remove_target FALHAR
*/
int	Shell::rmdir(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argenv;
	bool verbose = false;
	bool ignore_non_empty = false;
	bool error = false;
	std::vector<std::string> operands;
	if (!this->rmdir_parse_args(argv, verbose, ignore_non_empty, operands)) return (1);
	for (size_t i = 0; i < operands.size(); i++) {
		std::string target;
		if (!this->rmdir_resolve_path(operands[i], target)) {
			this->printf("rmdir: failed to remove '%s': %s\n", operands[i].c_str(), strerror(errno));
			error = true;
			continue;
		}
		if (!this->rmdir_remove_target(target, operands[i], verbose, ignore_non_empty)) error = true;
	}
	return ((error) ? 1 : 0);
}

/**
 * @author elguesabal
 * @brief INTERPRETA OS ARGUMENTOS DO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param verbose REFERENCIA QUE INDICA SE A FLAG -v FOI INFORMADA
 * @param ignore_non_empty REFERENCIA QUE INDICA SE A FLAG --ignore-fail-on-non-empty FOI INFORMADA
 * @param operands VETOR QUE ARMAZENA OS CAMINHOS RECEBIDOS COMO ARGUMENTOS
 * @return RETORNA true SE OS ARGUMENTOS FOREM VALIDOS
 * @return RETORNA false SE HOUVER UMA FLAG INVALIDA
 * @return RETORNA false SE NAO HOUVER ARGUMENTOS INDICANDO O PATH
*/
bool	Shell::rmdir_parse_args(char **argv, bool &verbose, bool &ignore_non_empty, std::vector<std::string> &operands) {
	bool options = true;
	for (int i = 1; argv && argv[i]; i++) {
		std::string arg(argv[i]);
		if (options && arg == "--") {
			options = false;
			continue;
		}
		if (options && arg == "--ignore-fail-on-non-empty") {
			ignore_non_empty = true;
			continue;
		}
		if (options && arg.size() > 1 && arg[0] == '-') {
			for (size_t j = 1; j < arg.size(); j++) {
				switch (arg[j]) {
					case 'v':
						verbose = true;
						break;
					default:
						this->printf("rmdir: invalid option -- '%c'\n", arg[j]);
						return (false);
				}
			}
			continue;
		}
		operands.push_back(arg);
	}
	if (operands.empty()) {
		this->printf("rmdir: missing operand\n");
		return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief RESOLVE E NORMALIZA O CAMINHO RECEBIDO
 * @param operand CAMINHO RECEBIDO COMO ARGUMENTO DO COMANDO
 * @param target REFERENCIA QUE ARMAZENA O CAMINHO ABSOLUTO E NORMALIZADO
 * @return RETORNA true SE O PATH FOR VALIDO
 * @return RETORNA false SE OPERAND FOR UMA STRING VAZIA
 * @return RETORNA false SE O PATH RESOLVIDO FOR UMA STRING VAZIA
 * @return RETORNA false SE O PATH RECEBIDO FOR O DIRETORIO RAIZ DO SISTEMA /
*/
bool	Shell::rmdir_resolve_path(const std::string &operand,
	std::string &target) {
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
 * @brief REMOVE UM DIRETORIO VAZIO
 * @param target CAMINHO ABSOLUTO E NORMALIZADO DO DIRETORIO
 * @param operand CAMINHO ORIGINAL RECEBIDO COMO ARGUMENTO DO COMANDO
 * @param verbose INDICA SE A FLAG -v ESTA ATIVA
 * @param ignore_non_empty INDICA SE A FLAG --ignore-fail-on-non-empty ESTA ATIVA
 * @return RETORNA true SE O PATH FOR REMOVIDO COM SUCESSO
 * @return RETORNA true SE O DIRETORIO NAO ESTIVER VAZIO E A FLAG CORRESPONDENTE ESTIVER ATIVA
 * @return RETORNA false SE remove_dir FALHAR
*/
bool	Shell::rmdir_remove_target(const std::string &target, const std::string &operand, bool verbose, bool ignore_non_empty) {
	if (!Sd::remove_dir(target.c_str())) {
		if (ignore_non_empty && errno == ENOTEMPTY) return (true);
		this->printf("rmdir: failed to remove '%s': %s\n", operand.c_str(), strerror(errno));
		return (false);
	}
	if (verbose) this->printf("rmdir: removing directory, '%s'\n", operand.c_str());
	return (true);
}