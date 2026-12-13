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