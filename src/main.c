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

int		absolute_path(const char *path){
	if (path[0] == '/')
		return 1;
	if (path[0] == '.' && path[1] == '/')
		return 1;
	if (path[0] == '.' && path[1] == '.' && path[2] == '/')
		return 1;
	
	return 0;
}

char	*strjoin(char *first, char *second){
	char	*toret;

	toret = calloc(1, strlen(first) + strlen(second) + 1);
	strcat(toret, first);
	strcat(toret, second);
	return toret;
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
	char	*curpath = NULL;
	char	*privileged_path;
	char	*temp_path;

	if (!path){
		tmp = find_env(*env_table, "HOME");
		if (!tmp){
			// error message in the future
			return;
		}
		if (tmp->env_value)
		{
			curpath = calloc(1, strlen(tmp->env_value) + 1);
			memcpy(curpath, tmp->env_value, strlen(tmp->env_value));
		}
	}
	// make absolute_path return different values for '/'   '.'   '..'
	else if (absolute_path(path)){
		// still need to check if '.' and '..' so i can change directly with current_working_dir
		if (path[0] == '/'){
			curpath = calloc(1, strlen(path) + 1);
			memcpy(curpath, path, strlen(path));
		}
		// if '.' or './' do nothing
		if (path[0] == '.' && ( path[1] == '\0' || (path[1] == '/' && path[2] == '\0')))
			return ;
		
		//curpath = calloc(1, strlen(tmp->env_value) + 1);
		//memcpy(curpath, tmp->env_value, strlen(tmp->env_value));
		printf("entered the absolute path\n");
	}
	else if ((tmp = find_env(*env_table, "CDPATH"))){
		privileged_path = strtok(tmp->env_value, " : ");
		while (privileged_path != NULL){
			temp_path = strjoin(privileged_path, (char *)path);
			// need to check if privileged_path + path exists if not go to next one
			free(temp_path);
			privileged_path = strtok(NULL, " : ");
		}
		// set curpath to the concat of the privileged_path + 
	}


	



	status = chdir(curpath);

	
	if (status == -1){
		errno = status;
		return ;
	}
	if (status == 1){
		memcpy(current_working_dir, curpath, strlen(curpath));
		// need first to check if PWD exists
		if (check_env_exists(*env_table, "PWD")){
			update_env_table(env_table, "PWD", current_working_dir);
		}
		//TODO: update current_working_dir


		
	}
	//char buf[PATH_MAX];
	//getcwd(buf, sizeof(buf));
	
	//update_env_table(env_table, "PWD", buf);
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
