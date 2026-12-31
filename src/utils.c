#include "../inc/header.h"

char	*strcjoin(char *str1, char car)
{
	if (!str1)
		return (NULL);

	char	*newstr = calloc(strlen(str1) + 2, sizeof(char));
	int	i = 0;

	while (str1[i])
	{
		newstr[i] = str1[i];
		i++;
	}
	free(str1);
	newstr[i] = car;
	newstr[i + 1] = '\0';
	return (newstr);
}

char	*strjoin(char *str1, char *str2)
{
	if (!str1 || !str2)
		return (NULL);

	char	*newstr = calloc(strlen(str1) + strlen(str2) + 1, sizeof(char));
	int	i = 0, y = 0;

	while (str1[i])
	{
		newstr[y] = str1[i];
		i++;
		y++;
	}
	free(str1);
	i = 0;
	while (str2[i])
	{
		newstr[y + i] = str2[i];
		i++;
	}
	free(str2);
	newstr[y + i] = '\0'; 
	return (newstr);
}

void	initialize(t_state *private, char **envp)
{
	int	i = 0;
	t_env *head;

	private->tokens = NULL;
	private->env_table = NULL; //protect for env -i
	private->hist_file = fopen(".42sh_hist", "w+");
	while (envp[i])
	{
		if (i == 0)
		{
			head = add_env_token(envp[i]); 
			private->env_table = head;
		}
		else
		{
			private->env_table->next = add_env_token(envp[i]);
			private->env_table = private->env_table->next;
		}
		i++;
	}
	if (i > 0)
		private->env_table = head;
	if (!private->env_table)
	{
		char	buffer[PATH_MAX];

		getcwd(buffer, PATH_MAX);
		private->env_table = calloc(1, sizeof(t_env));
		private->env_table->env_key = strdup("PWD");
		private->env_table->env_value = strdup(buffer);
		private->env_table->next = NULL;
	}
}

t_list	*new_token(char	*content)
{
	t_list	*toret;

	toret = (t_list	*)calloc(1, sizeof(t_list));
	toret->content = strdup(content);
	toret->next = NULL;
	toret->type = string;
	return (toret);
}

char	*strdup_cut(char *str, char c)
{
	char	*toret;
	int		i = 0;

	while (str[i] && str[i] != c)
		i++;
	toret = calloc(i + 1, sizeof(char));
	i = 0;
	while (str[i] && str[i] != c)
	{
		toret[i] = str[i];
		i++;
	}
	toret[i] = '\0';
	return (toret) ; 
}

int		is_seperator(char *line)
{
	if (strcmp(line, "|") == 0)
		return (1); //pipe
	else if (strcmp(line, ";") == 0)
		return (2); //separators
	else if (strcmp(line, "&&") == 0 || strcmp(line, "||") == 0)
		return (3); //logical operators
	else if (strcmp(line, ">") == 0 || strcmp(line, "<"))
		return (4); //redirection
	else if (strcmp(line, ">>") == 0 || strcmp(line, "<<"))
		return (4); //redirection
	else if (strcmp(line, ">&") == 0 || strcmp(line, "&<"))
		return (4); //redirection
	return (0);
}

void	print_list(t_list *tokens)
{
	int	i = 0;
	while (tokens)
	{
		printf("[%d | %d | %s]", i, tokens->type, tokens->content);
		i++;
		if (tokens->next)
			printf("%s", "->");
		tokens = tokens->next;
	}
	printf("\n");
}

int		is_quote(char c)
{
	if (c == DOUBLE_QUOTE)
		return (DOUBLE_QUOTE);
	else if (c == SINGLE_QUOTE)
		return (SINGLE_QUOTE);
	else
		return (-1);
}

void	print_env(t_env *env)
{
	while (env)
	{
		printf("%s:", env->env_key);
		printf("%s\n", env->env_value);
		env = env->next;
	}
}
