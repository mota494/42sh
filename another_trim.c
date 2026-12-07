#include "inc/header.h"


#define DOT 1
#define DOT_DOT 2

int	is_dot(char *string){
	if (string[0] == '.' && (string[1] == '/' || string[1] == '\0'))
		return DOT;
	if (string[0] == '.' && string[1] == '.' && (string[2] == '/' || string[2] == '\0'))
		return DOT_DOT;
	return 0;
}

char	*canonical_form(char *string){
	char *new_string = NULL;
	char temp_string[PATH_MAX];
	int len = 0;
	int i = 0;
	int skip = 0;

	int j = 0;
	while (string[i]){
		if (string[i] == '/'){
			if (skip == 0){
				temp_string[j++] = string[i];
				len++;
			}
			i++;
			skip = is_dot(&string[i]);
			if (skip == DOT_DOT){
			// struct stat *exist = malloc(sizeof(struct stat));
				// if (stat(temp_string, exist) == -1){
					// free(exist);
					// TODO: put the error message and errno
					// return NULL;
				// }
				temp_string[--j] = '\0';
				while (temp_string[j] != '/'){
					temp_string[j--] = '\0';
					len--;
				}
				j++;
			}
			continue;
		}
		if (skip){
			i++;
			continue;
		}
		else {
			temp_string[j++] = string[i];
			i++;
			len++;
		}
	}
	temp_string[j] = '\0';

	printf("TEMP STRING: %s\n", temp_string);

	// calloc can be the strlen of the temp_string
	new_string = calloc(len + 1, sizeof(char *));
	i = 0;
	printf("LEN: %d\n", len);
	while (temp_string[i]){
		new_string[i] = string[i];
		i++;
	}
	new_string[i] = '\0';
	printf("J: %d\nLEN: %d\n", j, len);
	return new_string;
}


int main(int argc, char **argv){
	char *trimed;

	if (argc == 2){
		trimed = canonical_form(argv[1]);
		printf("NEW STRING: %s\n", trimed);
	}

	return 0;
}
