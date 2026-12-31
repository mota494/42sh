#include "../inc/header.h"

int exit_code;

void	to_history(char *line, t_state *private)
{
	add_history(line);
	fprintf(private->hist_file, "%s", line);
}	

void	free_all(t_state *private, char *line)
{
	t_list *helper;
	t_list *temp;

	free(line);
	helper = private->tokens;
	while (helper)
	{
		free(helper->content);
		temp = helper;
		helper = helper->next;
		free(temp);
	}
}

void	free_final(t_state *private)
{
	t_env *helper;
	t_env *temp;

	helper = private->env_table;
	while (helper)
	{
		free(helper->env_value);
		free(helper->env_key);
		temp = helper;
		helper = helper->next;
		free(temp);
	}
	fclose(private->hist_file);
}

void	main_loop(t_state *private)
{
	char	*line;
	int	i = 0;

	while (i != 2)
	{
		line = readline("42sh> ");
		if (line && strlen(line) > 0)
		{
			to_history(line, private);
			line = parser(line, private);
			free_all(private, line);
		}
		i++;
	}
}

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
	free_final(&private);
	return (exit_code);
}
