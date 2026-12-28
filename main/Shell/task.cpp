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
  |  run_shellrc                                                               |
  |  run_shell                                                                 |
  |  run_input                                                                 |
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
	shell->run_shellrc();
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
 * @brief EXECUTA OS COMANDOS DO ARQUIVO /home/USER/.shellrc ANTES DE INICIAR E ENTREGAR O CONTROLE AO USUARIO
*/
void	Shell::run_shellrc(void) {
	std::vector<std::string> commands = Sd::read_file_lines((this->home + "/.shellrc").c_str());
	for (int i = 0; i < commands.size(); i++) {
		if (commands[i][0] == '#') continue;
		int status_code = this->run_input(commands[i]);
		this->update_environment("?", std::to_string(status_code));
	}
}

/**
 * @author elguesabal
 * @brief EXCUTA O LOOP PRINCIPAL DO SHELL
*/
void	Shell::run_shell(void) {
	while (this->logged_in) {
		std::string input = this->readline((this->user + "@VampetaOS:" + ((this->path == "/home/" + this->user) ? "~" : this->path) + "$ ").c_str());
		this->new_history(input);
		int status_code = this->run_input(input);
		this->update_environment("?", std::to_string(status_code));
	}
}

/**
 * @author elguesabal
 * @brief METODO QUE RECEBE O INPUT E EXECUTA O COMANDO CHAMANDO this->run_command
 * @param input COMANDO RECEBIDO PARA SER INTERPRETADO PELO SHELL
 * @return RETORNA return_code QUE REPRESENTA O STATUS CODE DE SAIDA DO COMANDO
*/
int	Shell::run_input(const std::string &input) {
	int argc;
	char **argv;
	int return_code = this->argument_manager(input, &argc, &argv);
	if (return_code != 0) return (return_code);
	if (this->search_greather_than(argv)) { // TALVEZ SEJA MELHOR FAZER ISSO DENTRO DE run_shell
		std::string new_input;
		int i = 0;
		while (argv[i]) {
			if (argv[i][0] == '>' && argv[i][1] == '\0') break;
			if (i != 0) new_input += " ";
			new_input += argv[i];
			i++;
		}
		int fd = Sd::open_file_truncate(((this->path + "/" + argv[i + 1]).c_str()));
		if (fd == -1) return (1);
		this->fd_output = fd;
		return_code = run_input(new_input);
		this->fd_output = this->fd;
		close(fd);
	} else {
		return_code = this->run_command(argc, argv, argv + argc + 1);
	}
	this->free_arguments(argv);
	return (return_code);
}

/**
 * @author elguesabal
 * @brief METODO QUE IDENTIFICA E EXECUTA O COMANDO
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA return_code QUE REPRESENTA O STATUS CODE DE SAIDA DO COMANDO
*/
int	Shell::run_command(int argc, char **argv, char **argenv) {
	int return_code = 0;

if (this->command.command == "test") {
	// int fd = Sd::open_file_append("/test.text");
	// if (fd == -1) {
	// 	::printf("deu erro\n");
	// 	return;
	// }
	// this->fd_output = fd;
	// this->printf("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa");
	// close(fd);
	// this->fd_output = this->fd;

	// this->printf("%d\n", this->return_code);
}

	if (this->is_variable_declaration(argv[0])) return_code = this->variable_declaration(argc, argv, argenv);
	else if (this->command.command == "useradd") return_code = this->useradd(argc, argv, argenv);
	else if (this->command.command == "passwd") return_code = this->passwd(argc, argv, argenv);
	else if (this->command.command == "pwd") return_code = this->pwd(argc, argv, argenv);
	else if (this->command.command == "ls") return_code = this->ls(argc, argv, argenv);
	else if (this->command.command == "cd") return_code = this->cd(argc, argv, argenv);
	else if (this->command.command == "mkdir") return_code = this->mkdir(argc, argv, argenv);
	else if (this->command.command == "rm") return_code = this->rm(argc, argv, argenv);
	else if (this->command.command == "rmdir") return_code = this->rmdir(argc, argv, argenv);
	else if (this->command.command == "echo") return_code = this->echo(argc, argv, argenv);
	else if (this->command.command == "cat") return_code = this->cat(argc, argv, argenv);
	else if (this->command.command == "env") return_code = this->env(argc, argv, argenv);
	else if (this->command.command == "export") return_code = this->command_export(argc, argv, argenv);
	else if (this->command.command == "unset") return_code = this->unset(argc, argv, argenv);
	else if (this->command.command == "clear") return_code = this->clear(argc, argv, argenv);
	else if (this->command.command == "man") return_code = this->man(argc, argv, argenv);
	else if (this->command.command == "exit") return_code = this->exit(argc, argv, argenv);
	else {
		this->printf("%s: command not found\n", this->command.command.c_str());
		return_code = 127;
	}
	return (return_code);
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