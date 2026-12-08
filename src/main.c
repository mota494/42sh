#include "header.h"


char	current_working_dir[PATH_MAX];


/*
 * TODO:change getlogin() for a const value in a struct for user
 *		til has priority for example HOME 1st then getpwnam_r	
 * another thing we can receive ~banana and will change be the home folder of the user banana
 */
char	*get_til(t_env *env_table)
{
	char	*toret;
	t_env	*tmp;
	
	tmp = env_table;
	if (tmp){
		while (tmp){
			if (strncmp(tmp->env_name, "HOME", strlen("HOME")) == 0){
				toret = strdup(tmp->env_value);
				return toret;
			}
			tmp = tmp->next;
		}
	}
		
	struct passwd pwd;
	struct passwd *result;
	char *buf;
	size_t bufsize;
	int status;
	
	bufsize = sysconf(_SC_GETPW_R_SIZE_MAX);
	buf = malloc(bufsize);
	status = getpwnam_r(getlogin(), &pwd, buf, bufsize, &result);
	if (result == NULL){
		if (status != 0)
			errno = status;		
		return NULL;
	}
	toret = strdup(pwd.pw_dir);
	free(buf);
	return (toret);
}

void	initialize(t_list *list)
{
	getcwd(current_working_dir, sizeof(current_working_dir));
	current_working_dir[strlen(current_working_dir)] = '/';
	list->env = NULL;
}

int main(int ac, char **av, char **envp)
{
	(void) ac;
	t_list	list;

	// if (ac != 1)
	// {
	// 	fprintf(stderr, "42sh doesn't take arguments\n");
	// 	return (1);
	// }
	initialize(&list);
	start_env(&list.env, envp);
	char *home_dir;
	home_dir = get_til(list.env);
	

	builtin_cd(av[1], &list.env);



	t_env	*temp;

	temp = list.env;
	while(temp){
		if (strcmp(temp->env_name, "PWD") == 0){
			printf("ENV PWD: %s\n", temp->env_value);
		}
		if (strcmp(temp->env_name, "OLDPWD") == 0){
			printf("ENV OLDPWD: %s\n", temp->env_value);
		}
		temp = temp->next;
	}
	
	char buf[PATH_MAX];
	getcwd(buf, sizeof(buf));
	printf("GETCWD: %s\n", buf);

	//print_env(list.env);
	free_env(list.env);
	free(home_dir);
	printf("Current Working Dir variable: %s\n", current_working_dir);
	return (0);
}
