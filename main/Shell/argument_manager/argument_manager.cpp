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
 * @return RETORNA 1 SE input ESTIVER VAZIO
 * @return RETORNA 1 SE argc FOR NULL
 * @return RETORNA 1 SE argv FOR NULL
 * @return RETORNA 1 SE parse_input FALHAR
 * @return RETORNA 1 SE fill_in_argc FALHAR
 * @return RETORNA 1 *argv FOR NULL DEPOIS DA ALOCACAO DE MEMORIA
 * @return RETORNA 1 SE fill_in_argv FALHAR
 * @return RETORNA 1 SE fill_in_argenv FALHAR
*/
int	Shell::argument_manager(const std::string &input, int *argc, char ***argv) {
	// if (input.empty() || argc == NULL || argv == NULL) return (1);
	if (argc == NULL || argv == NULL || !this->validate_input(input)) return (1);
	*argc = 0;
	*argv = NULL;
	std::string command = input;
	this->quotes(command);
	this->remove_quotes(command);
	this->expand_variable(command);
	std::vector<std::string> new_input = this->input_vector(command);
	this->restore_characters(new_input);
	if (this->parse_input(new_input) != 0) return (1);
	if (this->fill_in_argc(new_input, argc) != 0) return (1);
	size_t exported_count = 0;
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (this->environment[i].exported) exported_count++;
	}
	*argv = new (std::nothrow) char*[*argc + 1 + exported_count + 1]();
	if (*argv == NULL) return (ESP_ERR_NO_MEM);
	if (this->fill_in_argv(new_input, *argv) != 0){
		delete[] *argv;
		*argv = NULL;
		return (ESP_ERR_NO_MEM);
	}
	if (this->fill_in_argenv((*argv + *argc + 1)) != 0) {
		for (int i = 0; i < *argc; i++) {
			delete[] (*argv)[i];
			(*argv)[i] = NULL;
		}
		delete[] *argv;
		*argv = NULL;
		return (ESP_ERR_NO_MEM);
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
 * @return RETORNA ESP_ERR_NO_MEM CASO ACONTECE ALGUM ERRO NA ALOCACAO DE MEMORIA
*/
int	Shell::fill_in_argv(const std::vector<std::string> &input, char **argv) {
	for (int i = 0; i < input.size(); i++) {
		argv[i] = new (std::nothrow) char[input[i].size() + 1];
		if (argv[i] == NULL) {
			for (int j = 0; j < i; j++) {
				delete[] argv[j];
                argv[j] = NULL;
			}
			return (ESP_ERR_NO_MEM);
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
 * @return RETORNA ESP_ERR_NO_MEM SE CASO ALGUMA ALOCACAO DE MEMORIA FALHE
*/
int	Shell::fill_in_argenv(char **argenv) {
	size_t index = 0;
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (!this->environment[i].exported) continue;
		const std::string env = this->environment[i].name + "=" + this->environment[i].value;
		argenv[index] = new (std::nothrow) char[env.size() + 1];
		if (argenv[index] == NULL) {
			for (size_t j = 0; j < index; j++) delete[] argenv[j];
			return (ESP_ERR_NO_MEM);
		}
		memcpy(argenv[index], env.c_str(), env.size() + 1);
		index++;
	}
	argenv[index] = NULL;
	return (0);
}











// bool	Shell::validate_input(const std::string &input) {
// 	enum TokenType {TOKEN_WORD, TOKEN_REDIRECTION, TOKEN_PIPE};
// 	std::vector<TokenType> tokens;
// 	bool single_quote = false;
// 	bool double_quote = false;
// 	bool escaped = false;
// 	bool word_started = false;
// 	for (size_t i = 0; i < input.size(); i++) {
// 		char c = input[i];
// 		if (escaped) {
// 			escaped = false;
// 			word_started = true;
// 			continue;
// 		}
// 		if (c == '\\' && !single_quote) {
// 			escaped = true;
// 			word_started = true;
// 			continue;
// 		}
// 		if (c == '\'' && !double_quote) {
// 			single_quote = !single_quote;
// 			word_started = true;
// 			continue;
// 		}
// 		if (c == '"' && !single_quote) {
// 			double_quote = !double_quote;
// 			word_started = true;
// 			continue;
// 		}
// 		if (single_quote || double_quote) continue;
// 		if (std::isspace(static_cast<unsigned char>(c))) {
// 			if (word_started) {
// 				tokens.push_back(TOKEN_WORD);
// 				word_started = false;
// 			}
// 			continue;
// 		}
// 		if (c == '>' || c == '<' || c == '|') {
// 			if (word_started) {
// 				tokens.push_back(TOKEN_WORD);
// 				word_started = false;
// 			}
// 			size_t count = 1;
// 			while (i + 1 < input.size() && input[i + 1] == c) {
// 				count++;
// 				i++;
// 			}
// 			if (c == '|') {
// 				if (count != 1) return (false);
// 				tokens.push_back(TOKEN_PIPE);
// 			} else {
// 				if (count > 2) return (false);
// 				tokens.push_back(TOKEN_REDIRECTION);
// 			}
// 			continue;
// 		}
// 		word_started = true;
// 	}
// 	if (single_quote || double_quote || escaped) return (false);
// 	if (word_started) tokens.push_back(TOKEN_WORD);
// 	if (tokens.empty()) return (true);
// 	bool expect_target = false;
// 	bool has_command = false;
// 	bool after_pipe = false;
// 	for (size_t i = 0; i < tokens.size(); i++) {
// 		if (tokens[i] == TOKEN_WORD) {
// 			if (expect_target) {
// 				expect_target = false;
// 			} else {
// 				has_command = true;
// 			}
// 		} else if (tokens[i] == TOKEN_REDIRECTION) {
// 			if (expect_target) return (false);
// 			expect_target = true;
// 		} else if (tokens[i] == TOKEN_PIPE) {
// 			if (expect_target || !has_command) return (false);
// 			has_command = false;
// 			after_pipe = true;
// 		}
// 	}
// 	if (expect_target) return (false);
// 	if (after_pipe && !has_command) return (false);
// 	return (true);
// }



bool	Shell::validate_input(const std::string &input) {
	if (input.empty()) return (false);
	if (!this->validate_single_quotes(input)) return (false);
	if (!this->validate_double_quotes(input)) return (false);
	return (true);
}

bool	Shell::validate_single_quotes(const std::string &input) {
	bool single_quote = false;
	bool double_quote = false;
	bool escaped = false;
	for (size_t i = 0; i < input.size(); i++) {
		char c = input[i];
		if (escaped) {
			escaped = false;
			continue;
		}
		if (c == '\\' && !single_quote) {
			escaped = true;
			continue;
		}
		if (c == '\'' && !double_quote) {
			single_quote = !single_quote;
			continue;
		}
		if (c == '"' && !single_quote) double_quote = !double_quote;
	}
	return (!single_quote && !double_quote);
}

bool	Shell::validate_double_quotes(const std::string &input) {
	bool double_quote = false;
	bool single_quote = false;
	bool escaped = false;
	for (size_t i = 0; i < input.size(); i++) {
		char c = input[i];
		if (escaped) {
			escaped = false;
			continue;
		}
		if (c == '\\' && !single_quote) {
			escaped = true;
			continue;
		}
		if (c == '\'' && !double_quote) {
			single_quote = !single_quote;
			continue;
		}
		if (c == '"' && !single_quote) double_quote = !double_quote;
	}
	return (!double_quote);
}