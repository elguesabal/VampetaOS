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
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief METODO RESPONSAVEL PELO COMANDO useradd
*/
void	Shell::useradd(void) {
	// Sd::write_file_append("/etc/passwd", (user + ":" + password + ":" + name + ":/home/" + user + "\n").c_str()); // DEVO BUSCAR AS INFORMACOES CORRETAMENTE DOS ARGUMENTOS
	this->printf("chegou no useradd\n");
}