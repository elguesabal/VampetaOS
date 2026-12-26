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
  |  closing_quotes                                                            |
  |  swap_caracter                                                             |
  |  remove_quotes                                                             |
  |  restore_characters                                                        |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief RECEBE O INPUT E VERIFICA SE TEM ASPAS E MULTIPLICA POR -1 OS CARACTERES QUE NAO DEVERIAM SER INTERPRETADOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::quotes(std::string &input) {
	int single_quotes = 0;
	int double_quotes = 0;
	for (size_t i = 0; i < input.size(); i++) {
		if (input[i] == '\'' && double_quotes == 0 && (single_quotes == 1 || closing_quotes(input, i, '\''))) {
			single_quotes++;
		} else if (input[i] == '"' && single_quotes == 0 && (double_quotes == 1 || closing_quotes(input, i, '"'))) {
			double_quotes++;
		}
		this->swap_caracter(&input[i], single_quotes, double_quotes);
		if (single_quotes == 2) {
			single_quotes = 0;
		} else if (double_quotes == 2) {
			double_quotes = 0;
		}
	}
}

/**
 * @author elguesabal
 * @brief RECEBE O INPUT E VERIFICA SE TEM ASPAS E MULTIPLICA POR -1 OS CARACTERES QUE NAO DEVERIAM SER INTERPRETADOS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @param pos POSICAO A ASPAS FOI ENCONTRADA
 * @param quote ASPA QUE FOI ENCONTRADA
 * @return RETORNA true SE OUVER UM FECHAMENTO DE ASPAS CORRESPONDENTE
 * @return RETORNA false SE NAO OUVER UM FECHAMENTO DE ASPAS CORRESPONDENTE
*/
bool	Shell::closing_quotes(const std::string &input, size_t pos, char quote) {
	if (pos >= input.size() || input[pos] != quote) return (false);
	for (size_t i = pos + 1; i < input.size(); ++i) {
		if (input[i] == quote) return (true);
	}
	return (false);
}

/**
 * @author elguesabal
 * @brief RECEBE O INPUT E VERIFICA SE TEM ASPAS E MULTIPLICA POR -1 OS CARACTERES QUE NAO DEVERIAM SER INTERPRETADOS
 * @param c ENDERECO DO CARACTER QUE DEVE SER MODIFICADO
 * @param single_quotes QUANTIDADE DE ASPAS SIMPLES
 * @param double_quotes QUANTIDADE DE ASPAS DUPLAS
*/
void	Shell::swap_caracter(char *c, int single_quotes, int double_quotes) {
	if (*c == ' ' && (single_quotes == 1 || double_quotes == 1)) {
		*c *= -1;
	} else if (*c == '\'' && double_quotes != 0 && single_quotes != 2) {
		*c *= -1;
	} else if (*c == '"' && single_quotes != 0 && double_quotes != 2) {
		*c *= -1;
	} else if (*c == '$' && single_quotes == 1) {
		*c *= -1;
	} else if (*c == '>' && (single_quotes == 1 || double_quotes == 1)) {
		*c *= -1;
	} else if (*c == '|' && (single_quotes == 1 || double_quotes == 1)) {
		*c *= -1;
	} else if (*c == '<' && (single_quotes == 1 || double_quotes == 1)) {
		*c *= -1;
	}
}

/**
 * @author elguesabal
 * @brief REMOVE AS ASPAS MAIS EXTERNAS QUE NAO DEVEM SER EXIBIDAS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::remove_quotes(std::string &input) {
    size_t quotes = 0;
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] != '\'' && input[i] != '"') {
            input[i - quotes] = input[i];
        } else {
            quotes++;
        }
    }
    input.resize(input.size() - quotes);
}

/**
 * @author elguesabal
 * @brief MULTIPLICA TODOS OS CARACTERES NEGATIVOS POR -1 PARA VOLTAR A STRING ORIGINAL APOS SER INTERPRETADO
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::restore_characters(std::vector<std::string> &input) {
	for (size_t i = 0; i < input.size(); i++) {
		for (size_t j = 0; j < input[i].size(); j++) {
			if (static_cast<signed char>(input[i][j]) < 0) input[i][j] *= -1;
		}
	}
}