/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/task.cpp                                                           |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  task_shell                                                                |
  |  wellcome_shell                                                            |
  |  run_shell                                                                 |
  |  run_command                                                               |
  |  stop_task_shell                                                           |
  |  free_arguments                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO QUE SERA USADO COMO HANDLER PARA A TASK DE EXECUCAO DE COMANDOS DOS SHELL
 * @param arg ARGUMENTO PASSADO NA CRIACAO DA TASK (ESSE ARGUMENTO RECEBE this DA PROPRIA CLASSE)
*/
void	Shell::task_shell(void *arg) {
	Shell *shell = static_cast<Shell *>(arg);
	if (shell->authentication_shell() != ESP_OK) shell->stop_task_shell();
	if (shell->wellcome_shell() != ESP_OK) shell->stop_task_shell();
	shell->run_shell();
	shell->stop_task_shell();
}

/**
 * @author elguesabal
 * @brief METODO QUE ENVIA A MENSAGEM DE BOAS VINDAS DO TERMINAL
 * @return RETORNA ESP_OK CASO A MENSAGEM DE BOAS VINDAS SEJA ENVIADA COM SUCESSO
 * @return RETORNA ESP_ERR_NO_MEM CASO ascii_art SEJA nullptr
 * @return RETORNA ESP_FAIL CASO this->printf FALHE
*/
esp_err_t	Shell::wellcome_shell(void) {
	extern const uint8_t ascii_art_start[] asm("_binary_ascii_art_start");
	extern const uint8_t ascii_art_end[] asm("_binary_ascii_art_end");
	size_t len = ascii_art_end - ascii_art_start;
	char *ascii_art = new (std::nothrow) char[len + 1];
	if (ascii_art == nullptr) return (ESP_ERR_NO_MEM);
	memcpy(ascii_art, ascii_art_start, len);
	ascii_art[len] = '\0';
	int ret = this->printf(ascii_art);
	delete[] ascii_art;
	if (ret == -1) return (ESP_FAIL);
	return (ESP_OK);
}

/**
 * @author elguesabal
 * @brief SALVA COMANDO E EXCUTA O LOOP PRINCIPAL DO SHELL
*/
void	Shell::run_shell(void) {
	while (this->logged_in) {
		std::string input = this->readline((this->user + "@VampetaOS:" + ((this->path == "/home/" + this->user) ? "~" : this->path) + "$ ").c_str());
		if (!input.empty()) this->run_command(input);
	}
}

																																												void	print_command(const Command &command) {
																																													::printf("command ---> %s\t", command.command.c_str());
																																													::printf("args ---> { ");
																																													for (size_t i = 0; i < command.args.size(); i++) {
																																														::printf("%s", command.args[i].c_str());
																																														if (i + 1 < command.args.size()) ::printf(", ");
																																													}
																																													::printf(" }\n");
																																												}
/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O INPUT E EXECUTA O COMANDO (METODO CHAMADO POR task_shell)
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
*/
void	Shell::run_command(const std::string &input) {
	this->new_history(input);
	int argc;
	char **argv;
	if (this->argument_manager(input, &argc, &argv) != ESP_OK) return;
// print_command(this->command);
// for (int i = 0; i < argc; i++) {
// 	::printf("%s\n", argv[i]);
// }
// int i = 0;
// while (argv[i]) {
// 	::printf("%s\n", argv[i]);
// 	i++;
// }
// i++;
// while (argv[i]) {
// 	::printf("%s\n", argv[i]);
// 	i++;
// }

if (this->command.command == "test") {
	int fd = Sd::open_file_append("/test.text");
	if (fd == -1) {
		::printf("deu erro\n");
		return;
	}
	this->fd_output = fd;
	this->printf("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	close(fd);
	this->fd_output = this->fd;
}
	if (this->command.command == "useradd") this->useradd(argc, argv, argv + argc + 1);
	else if (this->command.command == "passwd") this->passwd(argc, argv, argv + argc + 1);
	else if (this->command.command == "pwd") this->pwd(argc, argv, argv + argc + 1);
	else if (this->command.command == "ls") this->ls(argc, argv, argv + argc + 1);
	else if (this->command.command == "cd") this->cd(argc, argv, argv + argc + 1);
	else if (this->command.command == "mkdir") this->mkdir(argc, argv, argv + argc + 1);
	else if (this->command.command == "rm") this->rm(argc, argv, argv + argc + 1);
	else if (this->command.command == "rmdir") this->rmdir(argc, argv, argv + argc + 1);
	else if (this->command.command == "echo") this->echo(argc, argv, argv + argc + 1);
	else if (this->command.command == "cat") this->cat(argc, argv, argv + argc + 1);
	else if (this->command.command == "env") this->env(argc, argv, argv + argc + 1);
	else if (this->command.command == "clear") this->clear(argc, argv, argv + argc + 1);
	else if (this->command.command == "man") this->man(argc, argv, argv + argc + 1);
	else if (this->command.command == "exit") this->exit(argc, argv, argv + argc + 1);
	else this->printf("%s: command not found\n", this->command.command.c_str());
	this->free_arguments(argv);
}

/**
 * @author elguesabal
 * @brief PARA A TASK DO SHELL
*/
void	Shell::stop_task_shell(void) {
	if (this->task != nullptr) {
		this->task = nullptr;
		vTaskDelete(NULL);
	}
}

/**
 * @author elguesabal
 * @brief METODO QUE LIBERA A MEMORIA DO COMANDO ARGUMENTOS E VARIAVEIS DE AMBIENTE ALOCADOS
 * @param argv ENDERECO DE MEMORIA QUE ARMAZENA O COMANDO ARGUMENTOS E DEPOIS DO PRIMEIRO NULL ARMAZENA VARIAVEIS DE AMBIENTE
*/
void	Shell::free_arguments(char **argv) {
	if (argv == NULL) return;
	int i = 0;
	while (argv[i]) {
		delete[] argv[i];
		i++;
	}
	i++;
	while (argv[i]) {
		delete[] argv[i];
		i++;
	}
	delete[] argv;
}