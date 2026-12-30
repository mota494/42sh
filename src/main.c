#include "../inc/header.h"

int exit_code;

void	to_history(char *line)
{
	FILE	*hist_file;

	add_history(line);
	hist_file = fopen(".42sh_hist", "w+");
	fprintf(hist_file, "%s", line);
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
			line = parser(line, private);
			free_all(private, line);
		}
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
