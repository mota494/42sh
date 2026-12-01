#include "header.h"


char	current_working_dir[PATH_MAX];


/*
 * TODO:change getlogin() for a const value in a struct for user
 *		til has priority for example HOME 1st then getpwnam_r	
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

int		check_dots(const char *path){
	if (strcmp(strtok((char *)path, "/"), "..") == 0)
		return 1;
	if (strcmp(strtok((char *)path, "/"), ".") == 0)
		return 1;
	
	return 0;
}


void	path_parser(const char *path, char curpath[PATH_MAX]){
	// first check `cd -` and `cd --`
	// `cd -` goes to OLDPWD
	// `cd --` goes to HOME

	if (path[0] == '/'){
		memcpy(curpath, path, strlen(path));
		return ;
	}
	// change this to check absolute path
	if (check_dots(path)){
		printf("entered the dot path aka absolute path\n");
	}
	// need to parse CDPATH with trim removing the ';'
	curpath[0] = '\0';
}



/*
 * TODO: parse the path ; change the arguments order ; need to receive flags
 * PWD only updates if it exists, OLDPWD only updates if PWD exists
 *
 */
void	builtin_cd(const char *path, t_env **env_table)
{
	int		status;
	t_env	*tmp;
	char	curpath[PATH_MAX];

	if (!path){
		tmp = find_env(*env_table, "HOME");
		if (!tmp){
			// error message in the future
			return;
		}
		if (tmp->env_value)
		{
			 memcpy(curpath, tmp->env_value, strlen(tmp->env_value));
		}
	}
	else{
		// parse the path
		path_parser(path, curpath);
		printf("NEW_PATH: %s\n", curpath);
	}


	



	status = chdir(curpath);

	
	if (status == -1){
		errno = status;
		return ;
	}
	if (status == 1){
		
	}
	char buf[PATH_MAX];
	getcwd(buf, sizeof(buf));
	
	update_env_table(env_table, "PWD", buf);
}

void	initialize(t_list *list)
{
	getcwd(current_working_dir, sizeof(current_working_dir));
	list->env = NULL;
}

int main(int ac, char **av, char **envp)
{
	(void) ac;
	(void) av;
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
			break;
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
