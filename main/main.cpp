/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /main.c                                                                   |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  test                                                                      |
  |  app_main                                                                  |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "VampetaOS.hpp"

#include "Sd/Sd.hpp"
#include "System/System.hpp"
#include "Wifi/Wifi.hpp"
#include "WebServer/WebServer.hpp"
#include "HttpServer/HttpServer.hpp"
#include "WebTerminal/WebTerminal.hpp"
#include "Shell/Shell.hpp"

/**
 * @author elguesabal
 * @brief FUNCAO PRINCIPAL
*/
extern "C" void	app_main(void) {
	if (!Sd::init_sd()) return;
	if (!System::init_system()) return;
	if (!Wifi::init_wifi()) return;
	if (!WebServer::init_webserver()) return;
	if (!HttpServer::init_httpserver()) return;
	if (!WebTerminal::init_webterminal()) return;
	if (!Shell::init_shell()) return;
	printf("\n");
	struct tm time_info = System::get_local_time();
	printf("System time: %02d/%02d/%04d %02d:%02d:%02d\n", time_info.tm_mday, time_info.tm_mon + 1, time_info.tm_year + 1900, time_info.tm_hour, time_info.tm_min, time_info.tm_sec);
	printf("Ip: %s\n", Wifi::ip().c_str());
	printf("VampetaOS\n");
}