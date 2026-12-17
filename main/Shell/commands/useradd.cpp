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
  |  useradd_user_exists                                                       |
  |  useradd_create_user                                                       |
  |  useradd_create_user_passwd                                                |
  |  useradd_create_user_shadow                                                |
  |  useradd_create_user_group                                                 |
  |  useradd_create_directory                                                  |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO useradd
 * @param argc QUANTIDADE DE ARGUMENTOS RECEBIDOS PELO COMANDO
 * @param argv ARRAY CONTENDO OS ARGUMENTOS PASSADOS AO COMANDO
 * @param argenv ARRAY CONTENDO AS VARIAVEIS DE AMBIENTE DO SISTEMA
 * @return RETORNA 0 SE O COMANDO RODAR SEM ERROS
 * @return RETORNA 1 SE O ARQUIVO /etc/passwd NAO EXISTIR
 * @return RETORNA 1 SE O ARQUIVO /etc/shadow NAO EXISTIR
 * @return RETORNA 1 SE O ARQUIVO /etc/group NAO EXISTIR
 * @return RETORNA 1 SE A FLAG -c FOR ENVIADA MAS NAO OUVER PROXIMO ARGUMENTO
 * @return RETORNA 1 SE EXISTIR UMA FLAG NAO EXISTENTE
 * @return RETORNA 1 SE O user FOR PASSADO DUAS VEZES OU DOIS ARGUMENTOS SEM ACOMPANHAMENTO DE FLAG FOREM PASSADOS
 * @return RETORNA 1 SE AO FIM DOS ARGUMENTOS user AINDA CONTINUAR VAZIO
 * @return RETORNA ret SE useradd_user_exists RETORNAR ALGO DIFERENTE DE 0
 * @return RETORNA ret SE useradd_create_user RETORNAR ALGO DIFERENTE DE 0
 * @return RETORNA ret SE useradd_create_directory RETORNAR ALGO DIFERENTE DE 0
*/
int	Shell::useradd(int argc, char **argv, char **argenv) {
	(void)argenv;
	if (!Sd::exist_file("/etc/passwd")) {
		this->printf("useradd: cannot open /etc/passwd\n");
		return (1);
	}
	if (!Sd::exist_file("/etc/shadow")) {
		this->printf("useradd: cannot open /etc/shadow\n");
		return (1);
	}
	if (!Sd::exist_file("/etc/group")) {
		this->printf("useradd: cannot open /etc/group\n");
		return (1);
	}
	bool create_home = false;
	std::string comment;
	std::string user;
	for (int i = 1; i < argc; i++) {
		std::string arg(argv[i]);
		if (arg == "-m") {
			create_home = true;
		} else if (arg == "-c") {
			if (++i >= argc) {
				this->printf("useradd: option '-c' requires an argument\n");
				return (1);
			}
			comment = argv[i];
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
	if (this->useradd_user_exists(user, create_home) != 0) return (1);
	if (this->useradd_create_user(user, comment, create_home) != 0) return (1);
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR VERIFICAR SE /home/<user> PODE SER CRIADO
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @param create_home INDICA SE O DIRETORIO HOME DO USUARIO DEVE SER CRIADO
 * @return RETORNA 0 SE O DIRETORIO PUDER SER CRIADO
 * @return RETORNA 1 CASO O USUARIO NAO SEJA ENCONTRADO EM /etc/passwd
 * @return RETORNA 1 CASO O USUARIO NAO SEJA ENCONTRADO EM /etc/shadow
 * @return RETORNA 1 CASO exist_dir FALHAR
 * @return RETORNA 1 CASO exist_file FALHAR
*/
int	Shell::useradd_user_exists(const std::string &user, bool create_home) {
	std::vector<std::string> passwd = Sd::read_file_lines("/etc/passwd");
	for (size_t i = 0; i < passwd.size(); i++) {
		size_t separator = passwd[i].find(':');
		if (separator == std::string::npos) continue;
		if (passwd[i].substr(0, separator) == user) {
			this->printf("useradd: user '%s' already exists\n", user.c_str());
			return (1);
		}
	}
	std::vector<std::string> shadow = Sd::read_file_lines("/etc/shadow");
	for (size_t i = 0; i < shadow.size(); i++) {
		size_t separator = shadow[i].find(':');
		if (separator == std::string::npos) continue;
		if (shadow[i].substr(0, separator) == user) {
			this->printf("useradd: user '%s' exists in /etc/shadow but not in /etc/passwd\n", user.c_str());
			return (1);
		}
	}
	if (create_home) {
		const std::string path = "/home/" + user;
		if (Sd::exist_file(path.c_str())) {
			this->printf("useradd: cannot create directory %s: File exists\n", path.c_str());
			return (1);
		}
		if (Sd::exist_dir(path.c_str())) this->printf("useradd: warning: the home directory %s already exists\n", path.c_str());
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O USUARIO
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @param comment COMENTARIO (CAMPO GECOS) ASSOCIADO AO USUARIO
 * @param create_home INDICA SE O DIRETORIO HOME DO USUARIO DEVE SER CRIADO
 * @return RETORNA 0 SE O USUARIO FOR CRIADO CORRETAMENTE
 * @return RETORNA 1 CASO useradd_create_user_passwd FALHAR
 * @return RETORNA 1 CASO useradd_create_user_shadow FALHAR
 * @return RETORNA 1 CASO useradd_create_directory FALHAR
*/
int	Shell::useradd_create_user(const std::string &user, const std::string &comment, bool create_home) {
	uid_t uid = this->useradd_get_next_uid();
	gid_t gid = this->useradd_get_next_gid();
	if (this->useradd_create_user_passwd(user, comment, uid, gid) != 0) return (1);
	if (this->useradd_create_user_shadow(user) != 0) return (1);
	if (this->useradd_create_user_group(user, gid) != 0) return (1);
	if (this->useradd_create_directory(user, create_home) != 0) return (1);
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR DESCOBRIR E RETORNAR O PROXIMO UID DISPONIVEL
 * @return RETORNA uid
*/
uid_t	Shell::useradd_get_next_uid(void) {
	std::vector<std::string> passwd = Sd::read_file_lines("/etc/passwd");
	uid_t uid = 1000;
	for (size_t i = 0; i < passwd.size(); i++) {
		size_t first = passwd[i].find(':');
		if (first == std::string::npos) continue;
		size_t second = passwd[i].find(':', first + 1);
		if (second == std::string::npos) continue;
		size_t third = passwd[i].find(':', second + 1);
		if (third == std::string::npos) continue;
		std::string uid_field = passwd[i].substr(second + 1, third - second - 1);
		char *end;
		unsigned long current_uid = strtoul(uid_field.c_str(), &end, 10);
		if (*end != '\0' || end == uid_field.c_str()) continue;
		if (current_uid >= uid) uid = current_uid + 1;
	}
	return (uid);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR DESCOBRIR E RETORNAR O PROXIMO GID DISPONIVEL
 * @return RETORNA gid
*/
gid_t	Shell::useradd_get_next_gid(void) {
	std::vector<std::string> group = Sd::read_file_lines("/etc/group");
	gid_t gid = 1000;
	for (size_t i = 0; i < group.size(); i++) {
		size_t first = group[i].find(':');
		if (first == std::string::npos) continue;
		size_t second = group[i].find(':', first + 1);
		if (second == std::string::npos) continue;
		size_t third = group[i].find(':', second + 1);
		if (third == std::string::npos) continue;
		std::string gid_field = group[i].substr(second + 1, third - second - 1);
		char *end;
		unsigned long current_gid = strtoul(gid_field.c_str(), &end, 10);
		if (*end != '\0' || end == gid_field.c_str()) continue;
		if (current_gid >= gid) gid = current_gid + 1;
	}
	return (gid);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O USUARIO EM /etc/passwd
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @param comment COMENTARIO (CAMPO GECOS) ASSOCIADO AO USUARIO
 * @param uid UID DISPONIVEL PARA O NOVO USUARIO
 * @param gid GID DISPONIVEL PARA O NOVO USUARIO
 * @return RETORNA 0 SE O USUARIO FOR CRIADO EM /etc/passwd CORRETAMENTE
 * @return RETORNA 1 CASO write_file_append FALHAR
*/
int	Shell::useradd_create_user_passwd(const std::string &user, const std::string &comment, uid_t uid, gid_t gid) {
	if (!Sd::write_file_append("/etc/passwd", ("\n" + user + ":" + "x" + ":" + std::to_string(uid) + ":" + std::to_string(gid) + ":" + comment + ":/home/" + user).c_str())) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O USUARIO EM /etc/shadow
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @return RETORNA 0 SE O USUARIO FOR CRIADO EM /etc/shadow CORRETAMENTE
 * @return RETORNA 1 CASO time FALHAR
 * @return RETORNA 1 CASO write_file_append FALHAR
*/
int	Shell::useradd_create_user_shadow(const std::string &user) {
	time_t timestamp = time(NULL);
	if (timestamp == -1){
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	if (!Sd::write_file_append("/etc/shadow", ("\n" + user + ":!:" + std::to_string(timestamp / 86400) + ":0:99999:7:::").c_str())) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O USUARIO EM /etc/group
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @param gid GID DISPONIVEL PARA O NOVO USUARIO
 * @return RETORNA 0 SE O USUARIO FOR CRIADO EM /etc/group CORRETAMENTE
 * @return RETORNA 1 CASO write_file_append FALHAR
*/
int	Shell::useradd_create_user_group(const std::string &user, gid_t gid) {
	if (!Sd::write_file_append("/etc/group", ("\n" + user + ":x:" + std::to_string(gid) + ":").c_str())) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	return (0);
}

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL POR CRIAR O DIRETORIO DO USUARIO
 * @param user NOME DO USUARIO QUE SERA CRIADO
 * @param create_home INDICA SE O DIRETORIO HOME DO USUARIO DEVE SER CRIADO
 * @return RETORNA 0 SE O DIRETORIO FOR CRIADO CORRETAMENTE
 * @return RETORNA 0 SE A FLAG -m FOR PASSADA
 * @return RETORNA 1 CASO copy_dir FALHE
 * @return RETORNA 1 CASO write_file_append FALHE
*/
int	Shell::useradd_create_directory(const std::string &user, bool create_home) {
	if (!create_home) return (0);
	if (!Sd::copy_dir("/etc/skel", ("/home/" + user).c_str())) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	if (!Sd::write_file_append(("/home/" + user + "/welcome.txt").c_str(), (" " + user + "!").c_str())) {
		this->printf("useradd: %s\n", strerror(errno));
		return (1);
	}
	return (0);
}