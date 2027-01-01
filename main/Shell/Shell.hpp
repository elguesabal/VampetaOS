/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/Shell.hpp                                                          |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#ifndef SHELL_H
#define SHELL_H

#include "../VampetaOS.hpp"
#include "../Sd/Sd.hpp"
#include "../WebServer/WebServer.hpp"

#define SHELL_INPUT_MAX 256

/**
 * @author elguesabal
 * @brief STRUCT RESPONSAVEL POR SALVAR UMA VARIAVEL DE AMBIENTE
*/
struct Variable {
	std::string	name;
	std::string	value;
	bool		exported;
};

/**
 * @author elguesabal
 * @brief STRUCT RESPONSAVEL POR ORGANIZAR OS COMANDOS E ARGUMENTOS
*/
struct Command {
	std::string					command;
	std::vector<std::string>	args;

	/**
	 * @author elguesabal
	 * @brief METODO RESPONSAVEL POR LIMPAR O COMMAND
	*/
	void	clear(void) {
		this->command.clear();
		this->args.clear();
	}
};

/**
 * @author elguesabal
 * @brief CLASSE RESPONSAVEL POR GERENCIAR O SHELL
*/
class Shell {
	private:
		uint16_t					port;
		int							fd;
		int							fd_output;
		TaskHandle_t				task;
		QueueHandle_t				queue;
		bool						logged_in;
		std::string					user;
		uid_t						uid;
		gid_t						gid;
		std::string					gecos;
		std::string					home;
		std::string					path;
		std::vector<Variable>		environment;
		Command						command;
		// bool						sudo;

	public:
		// /Shell/shell.cpp
		static bool					init_shell(void);
		Shell(const WebSocket_connect &connect);
		~Shell(void);
		bool						is_initialized(void) const;

		// /Shell/input.cpp
		void						input_shell(const char *input);

	private:
		// /Shell/directory.cpp
		static bool					check_dir(void);

		// /Shell/task.cpp
		static void					task_shell(void *arg);
		esp_err_t					wellcome_shell(void);
		void						run_shellrc(void);
		void						run_shell(void);
		int							run_input(const std::string &input);
		int							run_command(int argc, char **argv, char **argenv);
		void						stop_task_shell(void);
		void						free_arguments(char **argv);

		// /Shell/input.cpp
		std::string					readline(const char *text);

		// /Shell/output.cpp
		// void		emit_output(const char *type, const char *output);
		// std::string	json_escape(const char *input);
		ssize_t						write(int fd, const void *buffer, size_t size);
		int							printf(const char *format, ...);

		// /Shell/authentication.cpp
		esp_err_t					authentication_shell(void);
		esp_err_t					login_shell(void);
		esp_err_t					create_user_shell(void);
		std::string					get_user_passwd(const std::string &user);
		std::string					get_user_shadow(const std::string &user);
		bool						save_user_shell(const std::string &passwd_user);
		void						save_environment(void);

		// /Shell/argument_manager/argument_manager.cpp
		int							argument_manager(const std::string &input, int *argc, char ***argv);
		std::vector<std::string>	input_vector(const std::string &input);
		void						separate_operators(std::vector<std::string> &input);
		int							validate_operators(const std::vector<std::string> &input);
		int							validate_greather_than(const std::vector<std::string> &input, size_t i);
		int							validate_greather_than_greather_than(const std::vector<std::string> &input, size_t i);
		int							validate_less_than(const std::vector<std::string> &input, size_t i);
		int							validate_less_than_less_than(const std::vector<std::string> &input, size_t i);
		int							validate_pipe(const std::vector<std::string> &input, size_t i);
		int							parse_input(const std::vector<std::string> &input);
		int							fill_in_argc(const std::vector<std::string> &input, int *argc);
		int							fill_in_argv(const std::vector<std::string> &input, char **argv);
		int							fill_in_argenv(char **argenv);

		// /Shell/argument_manager/shell_history.cpp
		esp_err_t					new_history(const std::string &input);

		// /Shell/argument_manager/environment.cpp
		bool						is_valid_name_variable(const std::string &name);
		bool						is_variable_declaration(const std::string &str);
		Variable					parse_variable(const std::string &str);
		Variable					*find_variable(const std::string &name);
		void						update_environment(const std::string &name, const std::string &value);
		void						update_environment(const std::string &name, const std::string &value, bool exported);
		void						update_environment(const Variable &variable);
		void						remove_variable(const std::string &name);
		void						expand_variable(std::vector<std::string> &input);

		// /Shell/argument_manager/quotes.cpp
		void						quotes(std::string &input);
		bool						closing_quotes(const std::string &input, size_t pos, char quote);
		void						swap_caracter(char *c, int single_quotes, int double_quotes);
		void						remove_quotes(std::string &input);
		void						restore_characters(std::vector<std::string> &input);

		// /Shell/argument_manager/greather_than.cpp
		bool						search_greather_than(char **argv);
		int							init_greather_than(char **argv);
		int							finish_greather_than(char **argv);

		// /Shell/commands/variable_declaration.cpp
		int							variable_declaration(int argc, char **argv, char **argenv);

		// /Shell/commands/useradd.cpp
		int							useradd(int argc, char **argv, char **argenv);
		int							useradd_user_exists(const std::string &user, bool create_home);
		int							useradd_create_user(const std::string &user, const std::string &comment, bool create_home);
		uid_t						useradd_get_next_uid(void);
		gid_t						useradd_get_next_gid(void);
		int							useradd_create_user_passwd(const std::string &user, const std::string &comment, uid_t uid, gid_t gid);
		int							useradd_create_user_shadow(const std::string &user);
		int							useradd_create_user_group(const std::string &user, gid_t gid);
		int							useradd_create_directory(const std::string &user, bool create_home);

		// /Shell/commands/passwd.cpp
		int							passwd(int argc, char **argv, char **argenv);
		std::string					passwd_get_user_line(std::vector<std::string> &shadow);
		bool						passwd_user_has_password(const std::string &shadow_user);
		bool						passwd_set_password(std::vector<std::string> &shadow, const std::string &shadow_user);
		bool						passwd_change_password(std::vector<std::string> &shadow, const std::string &shadow_user);
		bool						passwd_update_shadow(std::vector<std::string> &shadow, const std::string &shadow_user, const std::string &password);

		// /Shell/commands/pwd.cpp
		int							pwd(int argc, char **argv, char **argenv);

		// /Shell/commands/ls.cpp
		int							ls(int argc, char **argv, char **argenv);
		int							ls_list_directory(void);
		int							ls_list_arguments(char **argv);

		// /Shell/commands/cd.cpp
		int							cd(int argc, char **argv, char **argenv);
		int							cd_change_directory(const std::string &path);
		void						update_path(const std::string &path);

		// /Shell/commands/mkdir.cpp
		int							mkdir(int argc, char **argv, char **argenv);
		bool						mkdir_parse_args(char **argv, bool &parents, std::vector<std::string> &operands);
		bool						mkdir_resolve_path(const std::string &operand, std::string &target);
		bool						mkdir_create_target(const std::string &target);
		bool						mkdir_create_parents(const std::string &target);

		// /Shell/commands/rm.cpp
		int							rm(int argc, char **argv, char **argenv);
		bool						rm_parse_args(char **argv, bool &force, bool &recursive, bool &remove_empty_dir, bool &verbose, std::vector<std::string> &operands);
		bool						rm_resolve_path(const std::string &operand, std::string &target);
		bool						rm_remove_target(const std::string &target, const std::string &operand, bool force, bool recursive, bool remove_empty_dir, bool verbose);

		// /Shell/commands/rmdir.cpp
		int							rmdir(int argc, char **argv, char **argenv);
		bool						rmdir_parse_args(char **argv, bool &verbose, bool &ignore_non_empty, std::vector<std::string> &operands);
		bool						rmdir_resolve_path(const std::string &operand, std::string &target);
		bool						rmdir_remove_target(const std::string &target, const std::string &operand, bool verbose, bool ignore_non_empty);

		// /Shell/commands/echo.cpp
		int							echo(int argc, char **argv, char **argenv);

		// /Shell/commands/cat.cpp
		int							cat(int argc, char **argv, char **argenv);
		int							cat_files(int argc, char **argv);
		int							cat_stdin(void);

		// /Shell/commands/env.cpp
		int							env(int argc, char **argv, char **argenv);

		// /Shell/commands/export.cpp
		int							command_export(int argc, char **argv, char **argenv);

		// /Shell/commands/unset.cpp
		int							unset(int argc, char **argv, char **argenv);

		// /Shell/commands/clear.cpp
		int							clear(int argc, char **argv, char **argenv);

		// /Shell/commands/man.cpp
		int							man(int argc, char **argv, char **argenv);
		void						man_useradd(void);

		// /Shell/commands/exit.cpp
		int							exit(int argc, char **argv, char **argenv);
		bool						is_number(const std::string &str);
};

#endif