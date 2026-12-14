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
  |  fill_in_argc                                                              |
  |  fill_in_argv                                                              |
  |  fill_in_argenvv                                                           |
  |  parse_input                                                               |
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
 * @return RETORNA ESP_OK SE AS VARIAVEIS FOREM PREENCHIDAS CORRETAMENTE
 * @return RETORNA 
*/
esp_err_t	Shell::argument_manager(const std::string &input, int *argc, char ***argv) {
if (!this->parse_input(input)) { // SALVA O input DENTRO DE this->command
	this->printf("ERROR INPUT\n");
	return (ESP_FAIL);
}



	if (argc == NULL || argv == NULL) return (ESP_ERR_INVALID_ARG);
	*argc = 0;
	*argv = NULL;
	std::vector<std::string> new_input = this->input_vector(input);
	if (this->fill_in_argc(new_input, argc) != ESP_OK) return (ESP_FAIL);
	*argv = new (std::nothrow) char*[*argc + 1 + this->environment.size() + 1]();
	if (*argv == NULL) return (ESP_ERR_NO_MEM);
	if (this->fill_in_argv(new_input, argv) != ESP_OK){
		delete[] *argv;
		*argv = NULL;
		return (ESP_ERR_NO_MEM);
	}
	if (this->fill_in_argenv(&(*argv) + *argc + 1) != ESP_OK) {
		for (int i = 0; i < *argc; i++) {
			delete[] (*argv)[i];
			(*argv)[i] = NULL;
		}
		delete[] *argv;
		*argv = NULL;
		return (ESP_ERR_NO_MEM);
	}
	return (ESP_OK);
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
 * @brief METODO QUE RECEBE O COMANDO DENTRO DE UM VECTOR CALCULA O TAMANHO DOS ARGUMENTOS E SALVA DENTRO DE argc
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param argc ENDERECO DE MEMORIA QUE VAI ARMAZENAR O TAMANHO DOS ARGUMENTOS DO COMANDO
 * @return RETORNA ESP_OK CASO argc SEJA SALVO COM SUCESSO
*/
esp_err_t	Shell::fill_in_argc(const std::vector<std::string> &input, int *argc) {
	*argc = input.size();
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O COMANDO DENTRO DE UM VECTOR E ALOCA MEMORIA E FAZ UMA COPIA DENTRO DE argv
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
 * @return RETORNA ESP_OK CASO argv SEJA SALVO COM SUCESSO
 * @return RETORNA ESP_ERR_NO_MEM CASO ACONTECE ALGUM ERRO NA ALOCACAO DE MEMORIA
*/
esp_err_t	Shell::fill_in_argv(const std::vector<std::string> &input, char ***argv) {
	for (int i = 0; i < input.size(); i++) {
		(*argv)[i] = new (std::nothrow) char[input[i].size() + 1];
		if ((*argv)[i] == NULL) {
			for (int j = 0; j < i; j++) {
				delete[] (*argv)[j];
                (*argv)[j] = NULL;
			}
			return (ESP_ERR_NO_MEM);
		}
		memcpy((*argv)[i], input[i].c_str(), input[i].size() + 1);
	}
	(*argv)[input.size()] = NULL;
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief METODO QUE ALOCA MEMORIA E FAZ UMA COPIA DENTRO DE argenv
 * @param argv ENDERECO DE MEMORIA QUE VAI ARMAZENAR AS VARIAVEIS DE AMBIENTE
 * @return RETORNA ESP_OK CASO argenv SEJA SALVO COM SUCESSO
 * @return RETORNA ESP_ERR_NO_MEM CASO ACONTECE ALGUM ERRO NA ALOCACAO DE MEMORIA
*/
esp_err_t	Shell::fill_in_argenv(char ***argenv) {			// TA DANDO VAZAMENTO DE MEMORIA E REINICIANDO O ESP32
	for (size_t i = 0; i < this->environment.size(); i++) {
		(*argenv)[i] = new (std::nothrow) char[this->environment[i].size() + 1];
		if ((*argenv)[i] == NULL) {
			for (size_t j = 0; j < i; j++) {
				delete[] (*argenv)[j];
				(*argenv)[j] = NULL;
			}
			return (ESP_ERR_NO_MEM);
		}
		memcpy((*argenv)[i], this->environment[i].c_str(), this->environment[i].size() + 1);
	}
	(*argenv)[this->environment.size()] = NULL;
	return (ESP_OK);
}



















/**
 * @author elguesabal
 * @brief INTERPRETA A ENTRADA RECEBIDA E SEPARA O COMANDO DOS SEUS ARGUMENTOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA true CASO A INTERPRETACAO SEJA REALIZADA COM SUCESSO
 * @return RETORNA false CASO A ENTRADA SEJA VAZIA OU NAO CONTENHA UM COMANDO VALIDO
*/
bool	Shell::parse_input(const std::string &input) {
	std::string copy(input);
	this->command.clear();
	if (copy.empty()) return (false);
	size_t pos;
	while ((pos = copy.find(' ')) != std::string::npos) {
		std::string arg = copy.substr(0, pos);
		if (!arg.empty()) this->command.args.push_back(arg);
		copy.erase(0, pos + 1);
	}
	if (!copy.empty()) this->command.args.push_back(copy);
	if (this->command.args.empty()) return (false);
	this->command.command = this->command.args[0];
	this->command.args.erase(this->command.args.begin());
	return (true);
}