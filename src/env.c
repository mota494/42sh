#include "header.h"

extern char	current_working_dir[PATH_MAX];

int	check_env_exists(t_env *env_table, char *name)
{
	t_env	*to_find;
	
		to_find = env_table;
		if (to_find){
			while (to_find)
			{
				if (strcmp(to_find->env_name, name) == 0)
					return 1;
				to_find = to_find->next;
			}
		}
		return 0;
}

// TODO: change this function name to get_env
t_env	*find_env(t_env *env_table, char *name)
{
	t_env	*to_find;

	to_find = env_table;
	if (to_find){
		while (to_find)
		{
			if (strcmp(to_find->env_name, name) == 0)
				return (to_find);
			to_find = to_find->next;
		}
	}
	return NULL;
}

void	update_env_table(t_env **env_table, char *name, char *value)
{
	t_env *to_edit;

	to_edit = *env_table;
	
	while (to_edit){
		if (strcmp(to_edit->env_name, name) == 0){
			free(to_edit->env_value);
			to_edit->env_value = malloc(strlen(value) + 1);
			memcpy(to_edit->env_value, value, strlen(value));
			to_edit->env_value[strlen(value)] = '\0';
			return;
		}
		to_edit = to_edit->next;
	}
}


void	free_env(t_env *env_table)
{
	t_env *tmp;

	while (env_table)
	{
		tmp = env_table;
		env_table = env_table->next;
		free(tmp->env_name);
		free(tmp->env_value);
		free(tmp);
	}

	free(env_table);
}

void	print_env(t_env *env_table)
{
	t_env	*to_print;

	to_print = env_table;

	while(to_print)
	{
		printf("%s=%s\n", to_print->env_name, to_print->env_value);
		to_print = to_print->next;
	}
}

t_env	*create_newenv(void *name, void *value)
{
	t_env	*new_node;
	
	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return NULL;
	new_node->env_name = strdup(name);
	if (!value)
		new_node->env_value = strdup("\0");
	else
		new_node->env_value = strdup(value);
	new_node->next = NULL;

	return new_node;
}

t_env	*find_envtail(t_env *env_table)
{
	if (env_table)
	{
		while (env_table->next != NULL)
			env_table = env_table->next;
		return env_table;
	}
	return NULL;
}

void	addenv_back(t_env **head, t_env *newenv)
{
	t_env	*tail;

	if (!newenv)
		return;
	if (!*head)
	{
		*head = newenv;
		return ;
	}

	tail = find_envtail(*head);
	tail->next = newenv;
}


// TODO: If it finds a SHLVL to +1 to the integer that it has atoi + 1;
// If it does not exists create with value 1
void	start_env(t_env **env_table, char **envp)
{
	char	buf[PATH_MAX];
	char	*name;
	char	*value;
	t_env	*newenv;
	t_env	*tmp;
	int		i = 0;
	int		len = 0;
	int		has_pwd = 0;

	if (!*envp){
		getcwd(buf, sizeof(buf));
		name = malloc(sizeof("PWD") + 1);
		strcpy(name, "PWD");
		newenv = create_newenv(name, buf);
		addenv_back(env_table, newenv);
		free(name);
		return ;
	}
	while (envp[i])
	{
		if ((len = strchr(envp[i], '=') - envp[i]))
		{
			name = malloc(len + 1);
			memcpy(name, envp[i], len);
			name[len] = '\0';
			
			value = malloc(strlen(strchr(envp[i], '=')));
			memcpy(value, envp[i] + len + 1, strlen(strchr(envp[i], '=')));
			if (strcmp(name, "PWD") == 0){
				has_pwd = 1;
				// fact check
				struct stat *env_pwd = malloc(sizeof(struct stat));
				struct stat *cwd = malloc(sizeof(struct stat));

				getcwd(buf, sizeof(buf));
				stat(value, env_pwd);
				stat(buf, cwd);
				if (env_pwd->st_ino != cwd->st_ino){
					//printf("NOT THE SAME:\n%ld: \n%ld: \n", env_pwd->st_ino, cwd->st_ino);
					free(value);
					value = calloc(strlen(buf), sizeof(char *));
					memcpy(value, buf, strlen(buf));
				}
				free(env_pwd);
				free(cwd);
			}

			newenv = create_newenv(name, value);
			addenv_back(env_table, newenv);
			free(name);
			if (value)
				free(value);
		}
		i++;
	}

	if (has_pwd == 0){
		getcwd(buf, sizeof(buf));
		name = malloc(sizeof("PWD") + 1);
		strcpy(name, "PWD");
		newenv = create_newenv(name, buf);
		addenv_back(env_table, newenv);
		free(name);
	}

	tmp = find_env(*env_table, "PWD");
	memcpy(current_working_dir, tmp->env_value, strlen(tmp->env_value));
	if (current_working_dir[strlen(current_working_dir) - 1] != '/')
	{
		current_working_dir[strlen(current_working_dir)] = '/';
		current_working_dir[strlen(current_working_dir)] = '\0';
	}
}
