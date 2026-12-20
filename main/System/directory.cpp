/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /System/directory.cpp                                                     |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  check_dir                                                                 |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "System.hpp"

/**
 * @author elguesabal
 * @brief VERIFICA SE OS ARQUIVOS NECESSARIOS ESTAO OK
 * @return RETORNA true PARA ARQUIVOS DE SISTEMA OK
 * @return RETORNA false SE check_directory FALHE
 * @return RETORNA false SE check_directory FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_directory FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_file FALHE
 * @return RETORNA false SE check_directory FALHE
*/
bool	System::check_dir(void) {
	if (!Sd::check_directory("/")) return (false);
	if (!Sd::check_directory("/etc")) return (false);
	if (!Sd::check_file("/etc/passwd", "root:x:0:0:root:/root")) return (false);
	if (!Sd::check_file("/etc/shadow", "root:*:19628:0:99999:7:::")) return (false);
	if (!Sd::check_file("/etc/group", "root:x:0:")) return (false);
	if (!Sd::check_directory("/etc/skel")) return (false);
	if (!Sd::check_file("/etc/skel/.shell_history")) return (false);
	if (!Sd::check_file("/etc/skel/.shellrc")) return (false);
	if (!Sd::check_file("/etc/skel/welcome.txt", "Welcome")) return (false);
	if (!Sd::check_directory("/home")) return (false);
	return (true);
}