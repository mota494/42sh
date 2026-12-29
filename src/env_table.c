#include "../inc/header.h"

t_env	*add_env_token(char *content)
{
	int	i = 0, y = 0;
	size_t	size = 0;
	t_env	*new_token = calloc(1, sizeof(t_env));

	new_token->env_key = strdup_cut(content, '=');
	while (content[i] != '=')
		i++;
	i++;
	y = i;
	while(content[i])
	{
		i++;
		size++;
	}
	new_token->env_value = calloc(size + 1, sizeof(char));
	i = 0;
	while(content[y])
	{
		new_token->env_value[i] = content[y];
		i++;
		y++;
	}
	new_token->env_value[i] = '\0';
	return (new_token);
}
