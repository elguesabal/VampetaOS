/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/export.cpp                                                |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  command_export                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO export
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE O NOME DA VARIAVEL DECLARADA NAO FOR VALIDO
*/
int	Shell::command_export(int argc, char **argv, char **argenv) {
	(void)argc;
	(void)argenv;
	int status = 0;
	for (int i = 1; argv[i]; i++) {
		std::string argument = argv[i];
		if (this->is_variable_declaration(argument)) {
			Variable variable = this->parse_variable(argument);
			variable.exported = true;
			this->update_environment(variable);
			continue;
		}
		if (!this->is_valid_name_variable(argument)) {
			this->printf("export: `%s': not a valid identifier\n", argv[i]);
			status = 1;
			continue;
		}
		Variable *existing = this->find_variable(argument);
		if (existing != NULL) {
			existing->exported = true;
			continue;
		}
	}
	return (status);
}