#include "../inc/header.h"

int exit_code;

void	to_history(char *line)
{
	FILE	*hist_file;

	add_history(line);
	hist_file = fopen(".42sh_hist", "w+");
	fprintf(hist_file, "%s", line);
}	

void	print_list(t_list *tokens)
{
	while (tokens)
	{
		printf("%s", tokens->content);
		tokens = tokens->next;
	}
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

void	main_loop(t_state *private)
{
	char	*line;

	while (1)
	{
		line = readline("42sh> ");
		if (line && strlen(line) > 0)
		{
			to_history(line);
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
	return (exit_code);
}
