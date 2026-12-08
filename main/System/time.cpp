/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /System/time.cpp                                                          |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  update_time                                                               |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "System.hpp"

/**
 * @author elguesabal
 * @brief SINCRONIZA O RELOGIO DO SISTEMA UTILIZANDO SNTP
 * @return RETORNA true CASO O HORARIO SEJA SINCRONIZADO
 * @return RETORNA false CASO A INICIALIZACAO OU SINCRONIZACAO FALHE
*/
bool	System::update_time(void) {
	esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
	esp_err_t ret = esp_netif_sntp_init(&config);
	if (ret != ESP_OK) {
		printf("SNTP init: %s\n", esp_err_to_name(ret));
		return (false);
	}
	ret = esp_netif_sntp_sync_wait(pdMS_TO_TICKS(15000));
	if (ret != ESP_OK) {
		printf("SNTP sync: %s\n", esp_err_to_name(ret));
		return (false);
	}
	setenv("TZ", "BRT3", 1);
	tzset();
	return (true);
}

/**
 * @author elguesabal
 * @brief BUSCA O HORARIO DO SISTEMA
 * @return RETORNA time_info CASO O HORARIO SEJA SINCRONIZADO
 * @return RETORNA time_info ZERADO CASO time FALHE
 * @return RETORNA time_info ZERADO CASO localtime_r FALHE
*/
struct tm	System::get_local_time(void) {
	time_t now = time(NULL);
	struct tm time_info = {};
	if (now == (time_t)-1) return (time_info);
	if (localtime_r(&now, &time_info) == NULL) return (time_info);
	return (time_info);
}