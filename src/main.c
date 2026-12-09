#include "../inc/header.h"

// exit_code cant be negative will change this later
int exit_code;

void	initialize(t_state *private, char **envp)
{
	(void) envp;

	getcwd(current_working_dir, sizeof(current_working_dir));
	current_working_dir[strlen(current_working_dir)] = '/';
	
	private->env_table = NULL;
	private->tokens = NULL;
	srand(time(NULL));
}

void	to_history(char *line)
{
	FILE	*hist_file;

	hist_file = fopen(".42sh_hist", "w+");
	fprintf(hist_file, "%s", line);
}

t_list	*new_token(char	*content)
{
	t_list	*toret;

	toret = (t_list	*)calloc(1, sizeof(t_list));
	toret->content = strdup(content);
	toret->next = NULL;
	return (toret);
}

void	parse_dq(char *line, int *i, t_list *tokens)
{
	int	count;
	(void)tokens;

	count = *i;
	while (line[count] != 34 && line[count])
		count++;
}

void	parser(t_state *private, char *line)
{
	int	i = 0;

	while (line[i])
	{
		if (line[i] == 34)
			parse_dq(line, &i, private->tokens);
		i++;
	}
}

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

void	main_loop(t_state *private)
{
	char	*line;

	while (1)
	{
		line = readline("42sh> ");
		if (line && strlen(line) > 0)
		{
			to_history(line);
			parser(private, line);
		}
	}
}
/*
int main(int ac, char **av, char **envp)
{
	(void) av;
	t_state	private;

	if (ac != 1)
	{
		fprintf(stderr, "42sh doesn't take arguments\n");
		return (1);
	}
	initialize(&private, envp);
	main_loop(&private);
	return (exit_code);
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



	builtin_pwd(&list.env);
	//print_env(list.env);
	free_env(list.env);
	free(home_dir);
	printf("Current Working Dir variable: %s\n", current_working_dir);
	return (0);
}*/
