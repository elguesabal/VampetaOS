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
// void	Shell::quotes(std::string &input) {
// 	bool single_quotes = false;
// 	bool double_quotes = false;
// 	for (size_t i = 0; i < input.size(); i++) {
// 		if (input[i] == '\'' && !double_quotes) {
// 			single_quotes = !single_quotes;
// 			// input[i] *= -1;
// 			input.erase(i, 1);
// 		} else if (input[i] == '"' && !single_quotes) {
// 			double_quotes = !double_quotes;
// 			// input[i] *= -1;
// 			input.erase(i, 1);
// 		} else if (single_quotes || double_quotes) {
// 			if (input[i] == ' ' || input[i] == '<' || input[i] == '>' || input[i] == '|') {
// 				input[i] *= -1;
// 			} else if (input[i] == '$' && single_quotes) {
// 				input[i] *= -1;
// 			} /* else (input[i] == '/' && double_quotes) {

// 			} */
// 		}
// 	}
// }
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
bool	Shell::closing_quotes(const std::string &input, size_t pos, char quote) {
	if (pos >= input.size() || input[pos] != quote) return (false);
	for (size_t i = pos + 1; i < input.size(); ++i) {
		if (input[i] == quote) return (true);
	}
	return (false);
}
void	Shell::swap_caracter(char *c, int single_quotes, int double_quotes) {
	if (*c == ' ' && (single_quotes == 1 || double_quotes == 1)) {
		*c *= -1;
	} else if (*c == '\'' && double_quotes == 0 && single_quotes != 0) {
		*c *= -1;
	} else if (*c == '"' && single_quotes == 0 && double_quotes != 0) {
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




// void	quotes(char *str)
// {
// 	int	single_quotes;
// 	int	double_quotes;

// 	single_quotes = 0;
// 	double_quotes = 0;
// 	while (*str)
// 	{
// 		if (*str == 39 && double_quotes == 0 && (single_quotes == 1 || closing_quotes(str, 39)))
// 			single_quotes++;
// 		else if (*str == 34 && single_quotes == 0 && (double_quotes == 1 || closing_quotes(str, 34)))
// 			double_quotes++;
// 		swap_caracter(str, single_quotes, double_quotes);
// 		if (single_quotes == 2)
// 			single_quotes = 0;
// 		else if (double_quotes == 2)
// 			double_quotes = 0;
// 		str++;
// 	}
// }
// int closing_quotes(char *str, char quotes)
// {
// 	if (str == NULL || *str != quotes)
// 		return (0);
// 	while (*str)
// 	{
// 		str++;
// 		if (*str == quotes)
// 			return (1);
// 	}
// 	return (0);
// }
// void	swap_caracter(char *c, int single_quotes, int double_quotes)
// {
// 	if (*c == '	' && single_quotes == 0 && double_quotes == 0)
// 		*c = ' ';
// 	else if (*c == ' ' && (single_quotes == 1 || double_quotes == 1))
// 		*c = '	';
// 	else if (*c == 39 && double_quotes == 0 && single_quotes != 0)
// 		*c = -1;
// 	else if (*c == 34 && single_quotes == 0 && double_quotes != 0)
// 		*c = -2;
// 	else if (*c == '$' && single_quotes == 1)
// 		*c = -3;
// 	else if (*c == '>' && (single_quotes == 1 || double_quotes == 1))
// 		*c = -4;
// 	else if (*c == '|' && (single_quotes == 1 || double_quotes == 1))
// 		*c = -5;
// 	else if (*c == '<' && (single_quotes == 1 || double_quotes == 1))
// 		*c = -6;
// }



/**
 * @author elguesabal
 * @brief REMOVE AS ASPAS MAIS EXTERNAS QUE NAO DEVEM SER EXIBIDAS
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::remove_quotes(std::string &input) {
	// for (size_t i = 0; i < input.size(); ) {
	// 	if (input[i] == '\'' || input[i] == '"') {
	// 		input.erase(i, 1);
	// 	} else {
	// 		i++;
	// 	}
	// }

    size_t quotes = 0;
    for (size_t i = 0; i < input.size(); i++) {
        if (static_cast<signed char>(input[i]) != -39 && static_cast<signed char>(input[i]) != -34) { // EU NAO QUERO REMOVER OS NUMEROS NEGATIVO (QUERO FAZER O CONTRAIO) (PIOR Q TA FUNCIONANDO ASSIM)
            input[i - quotes] = input[i];
        } else {
            quotes++;
        }
    }
    input.resize(input.size() - quotes);
}

void	Shell::restore_characters(std::vector<std::string> &input) {
	for (size_t i = 0; i < input.size(); i++) {
		for (size_t j = 0; j < input[i].size(); j++) {
			if (static_cast<signed char>(input[i][j]) < 0) input[i][j] *= -1;
		}
	}
}