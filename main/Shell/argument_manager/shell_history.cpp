/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/argument_manager.cpp                              |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  new_history                                                               |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

/**
 * @author elguesabal
 * @brief SALVA O HISTORICO DO COMANDO EM /home/user/.shell_history
 * @param input COMANDO RECEBIDO PELO SHELL
 * @return RETORNA true CASO O HISTORICO TENHA SIDO SALVO COM SUCESSO
 * @return RETORNA false CASO write_file_append FALHE
*/
bool	Shell::new_history(const std::string &input) {
	if (!Sd::write_file_append((this->home + "/.shell_history").c_str(), (input + "\n").c_str())) return (false);
	return (true);
}