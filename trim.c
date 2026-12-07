#include <stdlib.h>
#include <stdio.h>

#define DOT 1;
#define DOT_DOT 2;

int	is_dot(char *string){
	if (string[0] == '.' && (string[1] == '/' || string[1] == '\0'))
		return DOT;
	if (string[0] == '.' && string[1] == '.' && (string[2] == '/' || string[2] == '\0'))
		return DOT_DOT;
	return 0;
}

char	*remove_dots(char *string){
	char *new_string = NULL;
	char len = 0;
	char i = 0;
	int skip = 0;

	while (string[i]){
		if (string[i] == '/'){
			i++;
			len++;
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
	i = 0;
	while (j < len){
		if (string[i] == '/'){
			new_string[j++] = string[i++];
			skip = is_dot(&string[i]);
		}
		if 
		new_string[j] = string[i];
	}
}






char	*trim(char *string, char *remove){
	char	*new_string;
	int 	i = 0;
	int 	len = 0;

	while  (string[i]){
		int j = 0;
		while (string[i] && remove[j]){
			if (string[i] == remove[j]){
				i++;
				j++;
			}
			else{
				break;
			}
		}
		//if (string[i] == '.' && string[i + 1] == '/'){
		//	i += 2;
		//	continue;
		//}
		if (j > 0)
			len += j;
		else
			len++;
		i++;
	}

	new_string = calloc(len + 1, sizeof(char *));

	i = 0;
	int j = 0;
	while (string[i]){
		if (string[i] == '.' && (string[i + 1] == '/' || string[i + 1] == '\0')){
			if (string[i + 1] == '\0')
				break;
			i += 2;
			continue;
		}
		new_string[j] = string[i];
		j++;
		i++;
	}
	new_string[j] = '\0';
	return new_string;
}


int main(int argc, char **argv){
	char *trimed;

	if (argc == 2){
		trimed = trim(argv[1], "./");
		printf("NEW STRING: %s\n", trimed);
	}

	return 0;
}
