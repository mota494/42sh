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

	while (string[i]){
		if (string[i] == '/'){
			if (skip == 0)
				len++;
			i++;
			skip = is_dot(&string[i]);
			continue;
		}
		if (skip)
			i++;
		else {
			i++;
			len++;
		}
	}

	new_string = calloc(len + 1, sizeof(char *));
	int j = 0;
	skip = 0;
	i = 0;
	printf("LEN: %d\n", len);
	while (j < len){
		if (string[i] == '/'){
			if (skip == 0){
				new_string[j++] = string[i];
			}
			i++;
			skip = is_dot(&string[i]);
		}
		if (skip == DOT){
			i++;
			continue;
		}
		new_string[j] = string[i];
		j++;
		i++;
	}
	new_string[j] = '\0';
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
