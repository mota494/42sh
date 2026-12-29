#include "../inc/header.h"

char	*get_token_str(char *line, int i, int y, int size)
{
	char	*toret;
	int		dex = 0;

	toret = calloc(size + 1, sizeof(char));
	while (y < i && line[y])
	{
		toret[dex] = line[y];
		y++;
		dex++;
	}
	toret[dex] = '\0'; 
	return (toret);
}

t_list	*get_token(char *line, int i, int y)
{
	int	size = i - y;
	t_list *new_token = calloc(1, sizeof(t_list));
	
	new_token->content = get_token_str(line, i, y, size);
	new_token->next = NULL;
	return (new_token);
}

void	tokenizer(char *line, t_state *private)
{
	int		i = 0, y = 0, count = 0;
	t_list	*head;

	while (line[i])
	{
		while (line[i] == SPC && line[i])
			i++;
		y = i;
		while (line[i] != SPC && line[i])
		{
			if (line[i] == DOUBLE_QUOTE)
			{
				i++;
				while (line[i] != DOUBLE_QUOTE)
					i++;
				i++;
			}
			else if (line[i] == SINGLE_QUOTE)
			{
				i++;
				while (line[i] != SINGLE_QUOTE)
					i++;
				i++;
			}
			else
				i++;
		}
		if (count == 0)
		{
			head = get_token(line, i, y);
			private->tokens = head;
		}
		else
		{
			private->tokens->next = get_token(line, i, y);
			private->tokens = private->tokens->next;
		}
		count++;
	}
	private->tokens = head;
}

void	identify(t_list	*tokens)
{
	tokens->type = control;
}

void	parser(char *line, t_state *private)
{
	tokenizer(line, private);
	print_list(private->tokens);
	identify(private->tokens);
	print_list(private->tokens);
}
