/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/argument_manager.cpp                              |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  argument_manager                                                          |
  |  input_vector                                                              |
  |  parse_input                                                               |
  |  fill_in_argc                                                              |
  |  fill_in_argv                                                              |
  |  fill_in_argenv                                                            |
  |  validate_operators                                                        |
  |  validate_greather_than                                                    |
  |  validate_greather_than_greather_than                                      |
  |  validate_less_than                                                        |
  |  validate_less_than_less_than                                              |
  |  validate_pipe                                                             |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO VAI PREENCHER AS VARIAVEIS argc argv e argenv COM input
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param argc ENDERECO DE MEMORIA QUE VAI ARMAZENAR O TAMANHO DOS ARGUMENTOS DO COMANDO
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
 * @return RETORNA 0 SE AS VARIAVEIS FOREM PREENCHIDAS CORRETAMENTE
 * @return RETORNA 2 SE input ESTIVER VAZIO
 * @return RETORNA 2 SE argc FOR NULL
 * @return RETORNA 2 SE argv FOR NULL
 * @return RETORNA 2 SE validate_input FALHAR
 * @return RETORNA 2 SE parse_input FALHAR
 * @return RETORNA 1 SE fill_in_argc FALHAR
 * @return RETORNA 125 *argv FOR NULL DEPOIS DA ALOCACAO DE MEMORIA
 * @return RETORNA 125 SE fill_in_argv FALHAR
 * @return RETORNA 125 SE fill_in_argenv FALHAR
*/
int	Shell::argument_manager(const std::string &input, int *argc, char ***argv) {
	if (input.empty() || argc == NULL || argv == NULL) return (2);
	this->new_history(input);
	*argc = 0;
	*argv = NULL;
	std::string command = input;
	this->quotes(command);
	this->remove_quotes(command);
	// this->expand_variable(command); // ISSO DEVERIA SER FEITO ANTES DE restore_characters
	// this->separate_redirection_operators(command);
	std::vector<std::string> new_input = this->input_vector(command); // TENHO Q SEPARAR OS OPERADORES > >> < << E |
	if (this->validate_operators(new_input) != 0) return (2);
	this->expand_variable(new_input);
	this->restore_characters(new_input);
	if (this->parse_input(new_input) != 0) return (2);
	if (this->fill_in_argc(new_input, argc) != 0) return (1);
	size_t exported_count = 0;
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (this->environment[i].exported) exported_count++;
	}
	*argv = new (std::nothrow) char*[*argc + 1 + exported_count + 1]();
	if (*argv == NULL) return (125);
	if (this->fill_in_argv(new_input, *argv) != 0){
		delete[] *argv;
		*argv = NULL;
		return (125);
	}
	if (this->fill_in_argenv((*argv + *argc + 1)) != 0) {
		for (int i = 0; i < *argc; i++) {
			delete[] (*argv)[i];
			(*argv)[i] = NULL;
		}
		delete[] *argv;
		*argv = NULL;
		return (125);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O COMANDO E RETORNA UM VECTOR APLICANDO SPLIT USANDO ESPACO COMO DELIMITADOR
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA UM VECTOR COM OS COMANDOS
 * @return RETORNA UM VECTOR VAZIO CASO input ESTEJA VAZIO
*/
std::vector<std::string>	Shell::input_vector(const std::string &input) {
	std::string copy(input);
	if (copy.empty()) return (std::vector<std::string>());
	std::vector<std::string> result;
	size_t start = 0;
	size_t end;
	while ((end = copy.find(" ", start)) != std::string::npos) {
		if (end > start) result.push_back(copy.substr(start, end - start));
		start = end + 1;
	}
	if (start < copy.size()) result.push_back(copy.substr(start));
	return (result);
}

/**
 * @author elguesabal
 * @brief INTERPRETA A ENTRADA RECEBIDA E SEPARA O COMANDO DOS SEUS ARGUMENTOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO A INTERPRETACAO SEJA REALIZADA COM SUCESSO
 * @return RETORNA 1 CASO A ENTRADA SEJA VAZIA
 * @return RETORNA 1 CASO A ENTRADA SEJA VAZIA OU NAO CONTENHA UM COMANDO VALIDO
*/
int	Shell::parse_input(const std::vector<std::string> &input) {
	this->command.clear();
	if (input.empty()) return (1);
	this->command.command = input[0];
	this->command.args.assign(input.begin() + 1, input.end());
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O COMANDO DENTRO DE UM VECTOR CALCULA O TAMANHO DOS ARGUMENTOS E SALVA DENTRO DE argc
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param argc ENDERECO DE MEMORIA QUE VAI ARMAZENAR O TAMANHO DOS ARGUMENTOS DO COMANDO
 * @return RETORNA 0 CASO argc SEJA SALVO COM SUCESSO
*/
int	Shell::fill_in_argc(const std::vector<std::string> &input, int *argc) {
	*argc = input.size();
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O COMANDO DENTRO DE UM VECTOR E ALOCA MEMORIA E FAZ UMA COPIA DENTRO DE argv
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
 * @return RETORNA 0 CASO argv SEJA SALVO COM SUCESSO
 * @return RETORNA 125 CASO ACONTECE ALGUM ERRO NA ALOCACAO DE MEMORIA
*/
int	Shell::fill_in_argv(const std::vector<std::string> &input, char **argv) {
	for (int i = 0; i < input.size(); i++) {
		argv[i] = new (std::nothrow) char[input[i].size() + 1];
		if (argv[i] == NULL) {
			for (int j = 0; j < i; j++) {
				delete[] argv[j];
                argv[j] = NULL;
			}
			return (125);
		}
		memcpy(argv[i], input[i].c_str(), input[i].size() + 1);
	}
	argv[input.size()] = NULL;
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO QUE ALOCA MEMORIA E FAZ UMA COPIA DENTRO DE argenv
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR AS VARIAVEIS DE AMBIENTE
 * @return RETORNA 0 CASO argenv SEJA SALVO COM SUCESSO
 * @return RETORNA 125 SE CASO ALGUMA ALOCACAO DE MEMORIA FALHE
*/
int	Shell::fill_in_argenv(char **argenv) {
	size_t index = 0;
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (!this->environment[i].exported) continue;
		const std::string env = this->environment[i].name + "=" + this->environment[i].value;
		argenv[index] = new (std::nothrow) char[env.size() + 1];
		if (argenv[index] == NULL) {
			for (size_t j = 0; j < index; j++) delete[] argenv[j];
			return (125);
		}
		memcpy(argenv[index], env.c_str(), env.size() + 1);
		index++;
	}
	argenv[index] = NULL;
	return (0);
}












/**
 * @author elguesabal
 * @brief VALIDA OS OPERADORES DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA return_code SE validate_greather_than FALHAR
 * @return RETORNA return_code SE validate_greather_than_greather_than FALHAR
 * @return RETORNA return_code SE validate_less_than FALHAR
 * @return RETORNA return_code SE validate_less_than_less_than FALHAR
 * @return RETORNA return_code SE validate_pipe FALHAR
*/
int	Shell::validate_operators(const std::vector<std::string> &input) {
	int return_code = 0;
	for (size_t i = 0; i < input.size() && return_code == 0; i++) {
		if (input[i] == ">") {
			return_code = this->validate_greather_than(input, i);
		} else if (input[i] == ">>") {
			return_code = this->validate_greather_than_greather_than(input, i);
		} else if (input[i] == "<") {
			return_code = this->validate_less_than(input, i);
		} else if (input[i] == "<<") {
			return_code = this->validate_less_than_less_than(input, i);
		} else if (input[i] == "|") {
			return_code = this->validate_pipe(input, i);
		}
	}
	return (return_code);
}

/**
 * @author elguesabal
 * @brief VALIDA O OPERADOR > DENTRO DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA 2 SE O ULTIMO TOKEN FOR UM >
 * @return RETORNA 2 SE O PROXIMO TOKEN FOR OUTRO OPERADOR
*/
int	Shell::validate_greather_than(const std::vector<std::string> &input, size_t i) {
	if (i + 1 == input.size()) {
		this->printf("syntax error near unexpected token `>'\n");
		return (2);
	} else if (i + 1 < input.size() && (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|")) {
		this->printf("syntax error near unexpected token `%s'", input[i + 1]);
		return (2);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief VALIDA O OPERADOR >> DENTRO DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA 2 SE O ULTIMO TOKEN FOR UM >>
 * @return RETORNA 2 SE O PROXIMO TOKEN FOR OUTRO OPERADOR
*/
int	Shell::validate_greather_than_greather_than(const std::vector<std::string> &input, size_t i) {
	if (i + 1 == input.size()) {
		this->printf("syntax error near unexpected token `>>'\n");
		return (2);
	} else if (i + 1 < input.size() && (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|")) {
		this->printf("syntax error near unexpected token `%s'", input[i + 1]);
		return (2);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief VALIDA O OPERADOR < DENTRO DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA 2 SE O ULTIMO TOKEN FOR UM <
 * @return RETORNA 2 SE O PROXIMO TOKEN FOR OUTRO OPERADOR
*/
int	Shell::validate_less_than(const std::vector<std::string> &input, size_t i) {
	if (i + 1 == input.size()) {
		this->printf("syntax error near unexpected token `<'\n");
		return (2);
	} else if (i + 1 < input.size() && (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|")) {
		this->printf("syntax error near unexpected token `%s'", input[i + 1]);
		return (2);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief VALIDA O OPERADOR << DENTRO DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA 2 SE O ULTIMO TOKEN FOR UM <<
 * @return RETORNA 2 SE O PROXIMO TOKEN FOR OUTRO OPERADOR
*/
int	Shell::validate_less_than_less_than(const std::vector<std::string> &input, size_t i) {
	if (i + 1 == input.size()) {
		this->printf("syntax error near unexpected token `<<'\n");
		return (2);
	} else if (i + 1 < input.size() && (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|")) {
		this->printf("syntax error near unexpected token `%s'", input[i + 1]);
		return (2);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief VALIDA O OPERADOR | DENTRO DO INPUT
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA 0 CASO O INPUT ESTEJA SEM ERROS
 * @return RETORNA 2 SE O ULTIMO TOKEN FOR UM |
 * @return RETORNA 2 SE O PRIMEIRO TOKEN FOR UM |
 * @return RETORNA 2 SE O PROXIMO TOKEN FOR OUTRO OPERADOR
*/
int	Shell::validate_pipe(const std::vector<std::string> &input, size_t i) {
	if (i + 1 == input.size()) {
		this->printf("syntax error near unexpected token `|'\n");
		return (2);
	} else if (i == 0) {
		this->printf("syntax error near unexpected token `|'\n");
		return (2);
	} else if (i + 1 < input.size() && (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|")) {
		this->printf("syntax error near unexpected token `%s'", input[i + 1]);
		return (2);
	}
	return (0);
}











// int	Shell::validate_input(const std::vector<std::string> &input) {
// 	for (size_t i = 0; i < input.size(); i++) {
// 		if (input[i] == ">" || input[i] == ">>" || input[i] == "<" || input[i] == "<<" || input[i] == "|") {
// 			if (this->validate_operator(input, i) != 0) return (2);
// 		}
// 	}
// 	return (0);
// }

// int	Shell::validate_operator(const std::vector<std::string> &input, size_t i) {
// 	if (i + 1 == input.size()) {
// 		this->printf("syntax error near unexpected token `%s'\n", input[i].c_str());
// 		return (2);
// 	} else if (input[i + 1] == ">" || input[i + 1] == ">>" || input[i + 1] == "<" || input[i + 1] == "<<" || input[i + 1] == "|") {
// 		this->printf("syntax error near unexpected token `%s'\n", input[i + 1].c_str());
// 		return (2);
// 	}
// 	return (0);
// }