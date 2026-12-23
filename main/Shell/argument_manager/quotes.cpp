/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/quotes.cpp                                        |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  quotes                                                                    |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief RECEBE O INPUT E VERIFICA SE TEM ASPAS E MULTIPLICA POR -1 OS CARACTERES QUE NAO DEVERIAM SER INTERPRETADOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
// void Shell::quotes(std::string &input) {
// 	int single_quotes = 0;
// 	int double_quotes = 0;
// 	for (size_t i = 0; i < input.size(); i++) {
// 		if (input[i] == '\'' && double_quotes == 0 && (single_quotes == 1 || input.find('\'', i + 1) != std::string::npos)) {
// 			single_quotes++;
// 			input[i] *= -1;
// 		} else if (input[i] == '"' && single_quotes == 0 && (double_quotes == 1 || input.find('"', i + 1) != std::string::npos)) {
// 			double_quotes++;
// 			input[i] *= -1;
// 		} else if (single_quotes == 1 || double_quotes == 1) {
// 			if (input[i] == ' ' || input[i] == '<' || input[i] == '>' || input[i] == '|') {
// 				input[i] *= -1;
// 			} else if (input[i] == '$' && single_quotes == 1) {
// 				input[i] *= -1;
// 			}
// 		}
// 		if (single_quotes == 2) {
// 			single_quotes = 0;
// 		} else if (double_quotes == 2) {
// 			double_quotes = 0;
// 		}
// 	}
// }

/**
 * @author elguesabal
 * @brief RECEBE O INPUT E VERIFICA SE TEM ASPAS E MULTIPLICA POR -1 OS CARACTERES QUE NAO DEVERIAM SER INTERPRETADOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::quotes(std::string &input) {
	bool single_quotes = false;
	bool double_quotes = false;
	for (size_t i = 0; i < input.size(); i++) {
		if (input[i] == '\'' && !double_quotes) {
			single_quotes = !single_quotes;
			input[i] *= -1;
		} else if (input[i] == '"' && !single_quotes) {
			double_quotes = !double_quotes;
			input[i] *= -1;
		} else if (single_quotes || double_quotes) {
			if (input[i] == ' ' || input[i] == '<' || input[i] == '>' || input[i] == '|') {
				input[i] *= -1;
			} else if (input[i] == '$' && single_quotes) {
				input[i] *= -1;
			}
		}
	}
}

void	Shell::remove_quotes(std::string &input) { // NAO ESTA REMOVENDO AS ASPAS MAIS EXTERNAS
	for (size_t i = 0; i < input.size(); ) {
		if (input[i] == '\'' || input[i] == '"') {
			input.erase(i, 1);
		} else {
			i++;
		}
	}
}

void	Shell::restore_characters(std::vector<std::string> &input) {
	for (size_t i = 0; i < input.size(); i++) {
		for (size_t j = 0; j < input[i].size(); j++) {
			if (static_cast<signed char>(input[i][j]) < 0) input[i][j] *= -1;
		}
	}
}