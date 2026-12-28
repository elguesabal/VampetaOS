/*
  + -------------------------------------------------------------------------- +
  |  o o o                                                          VampetaOS  |
  + -------------------------------------------------------------------------- +
  |                                                                            |
  |  elguesabal@VampetaOS:~$ pwd                                               |
  |  /Shell/argument_manager/greather_than.cpp                                 |
  |                                                                            |
  |  elguesabal@VampetaOS:~$ functions                                         |
  |  greather_than                                                             |
  |                                                                            |
  + -------------------------------------------------------------------------- +
*/

#include "../Shell.hpp"

// void	Shell::greather_than(void) {

// }

bool	Shell::search_greather_than(char **argv) {
	for (int i = 0; argv[i]; i++) {
		for (int j = 0; argv[i][j]; j++) {
			if (argv[i][j] == '>') return (true);
		}
	}
	return (false);
}