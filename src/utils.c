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
	(void) envp;

	private->env_table = NULL;
	private->tokens = NULL;
	srand(time(NULL));
}

t_list	*new_token(char	*content)
{
	t_list	*toret;

	toret = (t_list	*)calloc(1, sizeof(t_list));
	toret->content = strdup(content);
	toret->next = NULL;
	return (toret);
}

