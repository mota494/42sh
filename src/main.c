#include "../inc/header.h"

int exit_code;

void	initialize(t_state *private, char **envp)
{
	(void) envp;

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

char	*parse_dq(char *line, int *i)
{
	int		count;
	char	*helper;

	*i += 1;
	count = *i;
	while (line[count] != DOUBLE_QUOTE && line[count])
		count++;
	helper = (char *)calloc(sizeof(char), count + 1);
	count = 0;
	while (line[*i] != DOUBLE_QUOTE && line[*i])
	{
		helper[count] = line[*i];
		count++;
		*i += 1;
	}	
	if (line[*i] == DOUBLE_QUOTE)
		*i += 1;
	helper[count + 1] = 0;
	return (helper);
}

char	*parse_sq(char *line, int *i)
{
	int		count;
	char	*helper;

	*i += 1;
	count = *i;
	while (line[count] != SINGLE_QUOTE && line[count])
		count++;
	helper = (char *)calloc(sizeof(char), count + 1);
	count = 0;
	while (line[*i] != SINGLE_QUOTE && line[*i])
	{
		helper[count] = line[*i];
		count++;
		*i += 1;
	}	
	if (line[*i] == SINGLE_QUOTE)
		*i += 1;
	helper[count + 1] = 0;
	return (helper);
}

char	*parse_spc(char *line, int *i)
{
	int		count;
	char	*helper;

	count = *i;
	while (line[count] != SPC && line[count])
		count++;
	helper = (char *)calloc(sizeof(char), count + 1);
	count = 0;
	while (line[*i] != SPC && line[*i])
	{
		helper[count] = line[*i];
		count++;
		*i += 1;
	}	
	if (line[*i] == SPC)
		*i += 1;
	helper[count + 1] = 0;
	return (helper);

}

void	print_list(t_list *tokens)
{
	while (tokens)
	{
		printf("%s", tokens->content);
		tokens = tokens->next;
	}
}

void	parser(t_state *private, char *line)
{
	int	i = 0, count = 0;
	char	*content;
	t_list	*head;

	while (line[i])
	{
		while (line[i] == SPC && line[i])
			i++;
		if (line[i] == DOUBLE_QUOTE)
			content = parse_dq(line, &i);
		else if (line[i] ==  SINGLE_QUOTE)
			content = parse_sq(line, &i);
		else
			content = parse_spc(line, &i);
		if (count == 0)
		{
			private->tokens = new_token(content);
			head = private->tokens;
		}
		else
		{
			private->tokens->next = new_token(content);
			private->tokens = private->tokens->next;
		}
		free(content);
		count++;
	}
	print_list(head);
	private->tokens = head;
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
			parser(private, line);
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
