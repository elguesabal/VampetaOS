/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/commnads/useradd.cpp                                               |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  useradd                                                                   |
  |  useradd_verify_directory                                                  |
  |  useradd_create_user                                                       |
  |  useradd_create_directory                                                  |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO useradd
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE O ARQUIVO /etc/passwd NAO EXISTIR
 * @return RETORNA 1 SE O ARQUIVO /etc/shadow NAO EXISTIR
 * @return RETORNA 1 SE A FLAG -c FOR ENVIADA MAS NAO OUVER PROXIMO ARGUMENTO
 * @return RETORNA 1 SE EXISTIR UMA FLAG NAO EXISTENTE
 * @return RETORNA 1 SE O user FOR PASSADO DUAS VEZES OU DOIS ARGUMENTOS SEM ACOMPANHAMENTO DE FLAG FOREM PASSADOS
 * @return RETORNA 1 SE AO FIM DOS ARGUMENTOS user AINDA CONTINUAR VAZIO
 * @return RETORNA ret SE useradd_verify_directory RETORNAR ALGO DIFERENTE DE 0
 * @return RETORNA ret SE useradd_create_user RETORNAR ALGO DIFERENTE DE 0
 * @return RETORNA ret SE useradd_create_directory RETORNAR ALGO DIFERENTE DE 0
*/
int	Shell::useradd(void) {
	if (!Sd::exist_file("/etc/passwd")) {
		this->printf("useradd: useradd: cannot open /etc/passwd\n");
		return (1);
	}
	if (!Sd::exist_file("/etc/shadow")) {
		this->printf("useradd: useradd: cannot open /etc/shadow\n");
		return (1);
	}
	bool create_home = false;
	std::string comment;
	std::string user;
	for (size_t i = 0; i < this->command.args.size(); i++) {
		const std::string &arg = this->command.args[i];
		if (arg == "-m") {
			create_home = true;
		} else if (arg == "-c") {
			if (++i >= this->command.args.size()) {
				this->printf("useradd: option '-c' requires an argument\n");
				return (1);
			}
			comment = this->command.args[i];
		} else if (!arg.empty() && arg[0] == '-') {
			this->printf("useradd: invalid option '%s'\n", arg.c_str());
			return (1);
		} else {
			if (!user.empty()) {
				this->printf("useradd: too many arguments\n");
				return (1);
			}
			user = arg;
		}
	}
	if (user.empty()) {
		this->printf("useradd: missing username\n");
		return (1);
	}
	if (Shell::useradd_verify_directory(user) != 0) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	if (Shell::useradd_create_user(user, comment) != 0) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	if (create_home) {
		if (Shell::useradd_create_directory(user) != 0) {
			this->printf("useradd: %s\n", strerror(errno));
			return (1);
		}
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR VERIFICAR SE /home/<user> PODE SER CRIADO
 * @return RETORNA 0 SE O DIRETORIO PUDER SER CRIADO
 * @return RETORNA -1 CASO exist_dir FALHAR
 * @return RETORNA -1 CASO exist_file FALHAR
*/
int	Shell::useradd_verify_directory(const std::string &user) {
	const std::string path = "/home/" + user;
	if (Sd::exist_dir(path.c_str())) return (1);
	if (Sd::exist_file(path.c_str())) return (1);
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O USUARIO EM /etc/passwd
 * @return RETORNA 0 SE O USUARIO FOR CRIADO CORRETAMENTE
 * @return RETORNA 1 CASO write_file_append FALHAR
 * @return RETORNA 1 CASO time FALHAR
*/
int	Shell::useradd_create_user(const std::string &user, const std::string &comment) {
	uid_t uid = 1000; // FALTA FAZER UM UID E GID EXCLUSIVOS PARA CADA USUARIO
	gid_t gid = 1000;
	if (!Sd::write_file_append("/etc/passwd", ("\n" + user + ":" + "x" + ":" + std::to_string(uid) + ":" + std::to_string(gid) + ":" + comment + ":/home/" + user).c_str())) return (1);
// username:password:UID:GID:GECOS:HOME
	time_t timestamp = time(NULL);
	if (timestamp == -1) return (1);
	if (!Sd::write_file_append("/etc/shadow", ("\n" + user + ":!:" + std::to_string(timestamp / 86400) + ":0:99999:7:::").c_str())) return (1);
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O DIRETORIO DO USUARIO
 * @return RETORNA 0 SE O DIRETORIO FOR CRIADO CORRETAMENTE
 * @return RETORNA -1 CASO copy_dir FALHAR
*/
int	Shell::useradd_create_directory(const std::string &user) {
	if (!Sd::copy_dir("/etc/skel", ("/home/" + user).c_str())) return (1);
	return (0);
}