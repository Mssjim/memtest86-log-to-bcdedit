#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

int main(int argc, char *argv[]) {
	char filename[256];
	if (argc < 2) {
		printf("Erro: Especifique o arquivo de log\nUso: %s <nome_do_arquivo>\n", argv[0]);
		getch();
		return 01;
	}

	strcpy(filename, argv[1]);

	FILE *file = fopen(filename, "r");
	if (file == NULL) {
		printf("Erro: Nao foi possivel abrir o arquivo %s\n", filename);
		getch();
		return 02;
	}

	char line[512];
	char adressess[100][20];
	int address_count = 0;
	while (fgets(line, sizeof(line), file)) {
		char *address_start = strstr(line, "Address: ");
		if (address_start != NULL) {
			address_start += strlen("Address: ");
			char *address_end = strstr(address_start, ", Expected");
			if (address_end != NULL) {
				size_t address_length = address_end - address_start - 3; // remove "3 last chars"
				if (address_length < 20) {
					if(address_count > 0) {
						int duplicate = 0;
						for (int i = 0; i < address_count; i++) {
							if (strncmp(adressess[i], address_start, address_length) == 0 && adressess[i][address_length] == '\0') {
								duplicate = 1;
								break;
							}
						}
						if (duplicate) {
							continue; // skip duplicate
						}
					}
					strncpy(adressess[address_count], address_start, address_length);
					adressess[address_count][address_length] = '\0'; // end string (this stop working if not set)
					printf("Address: %s\n", adressess[address_count]);
					address_count++;
				} else { 
					printf("Warning: Address too long [%s], skipping\n", address_start);
				}
			}
		}
	}

	fclose(file);

	printf("\nCommand line to use:\n");
	printf("bcdedit /set {badmemory} badmemorylist ");
	for (int i = 0; i < address_count; i++) {
		printf("0x%s ", adressess[i]);
	}
	printf("\n");

	getch();

	return 0;
}
