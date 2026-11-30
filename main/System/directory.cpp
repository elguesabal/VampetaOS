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
*/
bool	System::check_dir(void) {
	if (!Sd::check_directory("/")) return (false);
	if (!Sd::check_directory("/etc")) return (false);
	if (!Sd::check_file("/etc/passwd")) return (false);
	return (true);
}