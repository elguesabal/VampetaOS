/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/authentication.cpp                                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  readline                                                                  |
  |  input_shell                                                               |
  |  parse_input                                                               |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "Shell.hpp"

/**
 * @author elguesabal
 * @brief BLOQUEIA O CODIGO ATE CHEGAR UM NOVO INPUT
 * @param text TEXTO QUE SERA PRINTADO ANTES DE BLOQUEAR DE ESPERAR UM INPUT
 * @return RETORNA UMA STRING COM O INPUT RECEBIDO
 * @return RETORNA UMA STRING VAZIA CASO text SEJA nullptr
 * @return RETORNA UMA STRING VAZIA CASO this->printf FALHE
 * @return RETORNA UMA STRING VAZIA CASO xQueueReceive FALHE
*/
std::string	Shell::readline(const char *text) {
	if (text == nullptr) return ("");
	if (this->printf(text) == -1) return ("");
	char input[SHELL_INPUT_MAX] = {};
	if (xQueueReceive(this->queue, input, portMAX_DELAY) != pdPASS) return ("");
	std::string result(input);
	if (!result.empty() && result.back() == '\n') result.pop_back();
	if (!result.empty() && result.back() == '\r') result.pop_back();
	return (result);
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE A NOTIFICACAO DE UM FRAME E ENVIA O COMANDO PARA A TASK RESOLVER DE FORMA ṔARALELA
 * @param input STRING RECEBIDA DO WEBSOCKET
*/
void	Shell::input_shell(const char *input) {
	if (input == nullptr) return;
	size_t len = strlen(input);
	if (len >= SHELL_INPUT_MAX) {
		this->printf("SHELL_INPUT_MAX\n");
		return;
	}
	char buffer[SHELL_INPUT_MAX] = {};
	memcpy(buffer, input, len);
	xQueueSend(queue, buffer, 0);
}

/**
 * @author elguesabal
 * @brief INTERPRETA A ENTRADA RECEBIDA E SEPARA O COMANDO DOS SEUS ARGUMENTOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA true CASO A INTERPRETACAO SEJA REALIZADA COM SUCESSO
 * @return RETORNA false CASO A ENTRADA SEJA VAZIA OU NAO CONTENHA UM COMANDO VALIDO
*/
bool	Shell::parse_input(std::string &input) {
	this->command.clear();
	if (input.empty()) return (false);
	size_t pos;
	while ((pos = input.find(' ')) != std::string::npos) {
		std::string arg = input.substr(0, pos);
		if (!arg.empty()) this->command.args.push_back(arg);
		input.erase(0, pos + 1);
	}
	if (!input.empty()) this->command.args.push_back(input);
	if (this->command.args.empty()) return (false);
	this->command.command = this->command.args[0];
	this->command.args.erase(this->command.args.begin());
	return (true);
}