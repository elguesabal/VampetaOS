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
	if (argc == NULL || argv == NULL) return (ESP_ERR_INVALID_ARG);
	*argc = 0;
	*argv = NULL;




// INTERPRETAR O input E SEPARAR SEU COMANDO DOS ARGUMENTOS
if (!this->parse_input(input)) {
	this->printf("ERROR INPUT\n");
	return (ESP_FAIL);
}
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