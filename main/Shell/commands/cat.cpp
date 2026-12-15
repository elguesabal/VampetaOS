/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/cat.cpp                                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  cat                                                                       |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO cat
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
*/
int	Shell::cat(int argc, char **argv, char **argenv) {
	// std::string content;
	// if (Sd::read_file((this->path + "/" + this->command.args[0]).c_str(), content)) this->printf("%s\n", content.c_str());
	// return (0);



	// ::printf("argc: %d\n\n", argc);
	// ::printf("argv:\n");
	// for (int i = 0; argv[i]; i++) {
	// 	::printf("%s\n", argv[i]);
	// }
	// ::printf("\nargenv:\n");
	// // for (int i = 0; argenv[i]; i++) {
	// // 	::printf("%s\n", argenv[i]);
	// // }
	// for (int i = argc + 1; argv[i]; i++) {
	// 	::printf("%s\n", argv[i]);
	// }



	std::string content;
	if (Sd::read_file((this->path + "/" + this->command.args[0]).c_str(), content)) this->printf("%s\n", content.c_str());
	return (0);
}