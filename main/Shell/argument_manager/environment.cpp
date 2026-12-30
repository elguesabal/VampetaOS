/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/environment.cpp                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  is_valid_variable                                                         |
  |  is_variable_declaration                                                   |
  |  parse_variable                                                            |
  |  exist_variable                                                            |
  |  find_variable                                                             |
  |  update_environment                                                        |
  |  update_environment                                                        |
  |  update_environment                                                        |
  |  remove_variable                                                           |
  |  expand_variable                                                           |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief VERIFICA SE UMA STRING E UM NOME DE VARIAVEL VALIDO
 * @param name NOME DA VARIAVEL
 * @return RETORNA true SE O NOME FOR VALIDO
 * @return RETORNA false SE O NOME FOR INVALIDO
*/
bool	Shell::is_valid_name_variable(const std::string &name) {
	if (name.empty()) return (false);
	if (!((name[0] >= 'A' && name[0] <= 'Z') || (name[0] >= 'a' && name[0] <= 'z') || name[0] == '_')) return (false);
	for (size_t i = 1; i < name.size(); i++) {
		if (!((name[i] >= 'A' && name[i] <= 'Z') || (name[i] >= 'a' && name[i] <= 'z') || (name[i] >= '0' && name[i] <= '9') || name[i] == '_')) return (false);
	}
	return (true);
}

/**
 * @author elguesabal
 * @brief RECEBE UMA STRING E VERIFICA SE E UMA DECLARACAO DE VARIAVEL DE AMBIENTE
 * @param str STRING COM A DECLARACAO DE VARIAVEL DE AMBIENTE
 * @return RETORNA true SE FOR UMA DECLARACAO DE VARIAVEL DE AMBIENTE
 * @return RETORNA false SE NAO FOR UMA DECLARACAO DE VARIAVEL DE AMBIENTE E NAO ENCONTRAR O SEPARADOR '='
*/
bool	Shell::is_variable_declaration(const std::string &str) {
	size_t separator = str.find('=');
	if (separator == std::string::npos) return (false);
	return (this->is_valid_name_variable(str.substr(0, separator)));
}

/**
 * @author elguesabal
 * @brief RECEBE UMA STRING E TENTA PREENCHER E RETORNAR UM Variable
 * @param str STRING COM A VARIAVEL DE AMBIENTE
 * @return RETORNA UM Variable PREENCHIDA CORRETAMENTE
 * @return RETORNA UM Variable VAZIO SE O SEPARADOR '=' NAO FOR ENCONTRADO
 * @return RETORNA UM Variable VAZIO SE O SEPARADOR '=' ESTIVER NA PRIMEIRA POSICAO
 * @return RETORNA UM Variable VAZIO SE O NOME DA VARIAVEL NAO FOR VALIDA
*/
Variable	Shell::parse_variable(const std::string &str) {
	Variable variable;
	if (!this->is_variable_declaration(str)) return (variable);
	size_t separator = str.find('=');
	variable.name = str.substr(0, separator);
	variable.value = str.substr(separator + 1);
	variable.exported = false;
	return (variable);
}

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS) E RETORNA O SEU ENDERECO DE MEMORIA
 * @param name NOME DA VARIAVEL DE AMBIENTE
 * @return RETORNA ENDERECO DE MEMORIA DA VARIAVEL SE ENCONTRAR A VARIAVEL DE AMBIENTE
 * @return RETORNA NULL SE NAO ENCONTRAR A VARIAVEL DE AMBIENTE
*/
Variable	*Shell::find_variable(const std::string &name) {
	if (name.empty()) return (NULL);
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (this->environment[i].name == name) return (&this->environment[i]);
	}
	return (NULL);
}

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS) E ATUALIZA ELA E CASO NAO EXISTA ADICIONA (NAO MODIFICA O ATRIBUTO exported)
 * @param name NOME DA VARIAVEL DE AMBIENTE
 * @param value VALOR DA VARIAVEL DE AMBIENTE
*/
void	Shell::update_environment(const std::string &name, const std::string &value) {
	if (name.empty()) return;
	Variable *variable = this->find_variable(name);
	if (variable == NULL) {
		this->environment.push_back({name, value, false});
		return;
	}
	variable->value = value;
}

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS) E ATUALIZA ELA E CASO NAO EXISTA ADICIONA (NAO MODIFICA O ATRIBUTO exported)
 * @param name NOME DA VARIAVEL DE AMBIENTE
 * @param value VALOR DA VARIAVEL DE AMBIENTE
 * @param exported BOOLEAN QUE INFORMA SE A VARIAVEL DE AMBIENTE ESTA EXPORTADA OU NAO
*/
void	Shell::update_environment(const std::string &name, const std::string &value, bool exported) {
	if (name.empty()) return;
	Variable *variable = this->find_variable(name);
	if (variable == NULL) {
		this->environment.push_back({name, value, exported});
		return;
	}
	variable->value = value;
	variable->exported = exported;
}

/**
 * @author elguesabal
 * @brief PROCURA UMA VARIAVEL DE AMBIENTE (INCLUSE AS NAO EXPORTADAS) E ATUALIZA ELA E CASO NAO EXISTA ADICIONA
 * @param variable INFORMACOES DA VARIAVEL DE AMBIENTE
*/
void	Shell::update_environment(const Variable &variable) {
	this->update_environment(variable.name, variable.value, variable.exported);
}

/**
 * @author elguesabal
 * @brief REMOVE UMA VARIAVEL DE AMBIENTE SE ELA EXISTIR
 * @param name NOME DA VARIAVEL DE AMBIENTE
*/
void	Shell::remove_variable(const std::string &name) {
	if (name.empty()) return;
	for (size_t i = 0; i < this->environment.size(); i++) {
		if (name == this->environment[i].name) {
			this->environment.erase(this->environment.begin() + i);
			return;
		}
	}
}

/**
 * @author elguesabal
 * @brief EXPANDE A VARIAVEL DE AMBIENTE SUBSTITUINDO SEU NOME PELO SEU VALOR
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
// void	Shell::expand_variable(std::string &input) {
// 	size_t i = 0;
// 	while (i < input.size()) {
// 		if (input[i] != '$') {
// 			i++;
// 			continue;
// 		}
// 		size_t start = i + 1;
// 		size_t end = start;
// 		bool braces = false;
// 		if (start < input.size() && input[start] == '{') {
// 			braces = true;
// 			start++;
// 			end = start;
// 			while (end < input.size() && input[end] != '}') end++;
// 			if (end == input.size()) {
// 				i++;
// 				continue;
// 			}
// 		}
// 		else {
// 			while (end < input.size() && ((input[end] >= 'A' && input[end] <= 'Z') || (input[end] >= 'a' && input[end] <= 'z') || (input[end] >= '0' && input[end] <= '9') || input[end] == '_')) end++;
// 		}
// 		std::string name = input.substr(start, end - start);
// 		if (!this->is_valid_name_variable(name)) {
// 			i++;
// 			continue;
// 		}
// 		Variable *variable = this->find_variable(name);
// 		std::string value;
// 		if (variable != NULL) value = variable->value;
// 		size_t length = end - i + (braces ? 1 : 0);
// 		input.replace(i, length, value);
// 		i += value.size();
// 	}
// }
void	Shell::expand_variable(std::vector<std::string> &input) {
	for (size_t j = 0; j < input.size(); j++) {
		size_t i = 0;
		while (i < input[j].size()) {
			if (input[j][i] != '$') {
				i++;
				continue;
			}
			size_t start = i + 1;
			size_t end = start;
			bool braces = false;
			if (start < input[j].size() && input[j][start] == '{') {
				braces = true;
				start++;
				end = start;
				while (end < input[j].size() && input[j][end] != '}') end++;
				if (end == input[j].size()) {
					i++;
					continue;
				}
			}
			else {
				while (end < input[j].size()
					&& ((input[j][end] >= 'A' && input[j][end] <= 'Z')
					|| (input[j][end] >= 'a' && input[j][end] <= 'z')
					|| (input[j][end] >= '0' && input[j][end] <= '9')
					|| input[j][end] == '_')) end++;
			}
			std::string name = input[j].substr(start, end - start);
			if (!this->is_valid_name_variable(name)) {
				i++;
				continue;
			}
			Variable *variable = this->find_variable(name);
			std::string value;
			if (variable != NULL) value = variable->value;
			size_t length = end - i + (braces ? 1 : 0);
			input[j].replace(i, length, value);
			i += value.size();
		}
	}
}