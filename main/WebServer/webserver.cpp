/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /WebServer/webserver.cpp                                                  |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  init_webserver                                                            |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "WebServer.hpp"

std::map<uint16_t, httpd_handle_t> WebServer::servers;

/**
 * @author elguesabal
 * @brief INICIA O WEBSERVER
 * @return RETORNA true EM CASO DO WEBSERVER INICIADO COM SUCESSO
*/
bool	WebServer::init_webserver(void) {
	printf("WebServer: OK\n");
	return (true);
}