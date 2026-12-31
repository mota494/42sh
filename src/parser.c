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

int	verify_o_quote(char *line)
{
	size_t i = 0;
	int		left_quote = 0;

	while (line[i])
	{
		left_quote = is_quote(line[i]);
		if (left_quote != -1)
		{
			i++;
			while (line[i] != left_quote && line[i])
				i++;
			if (line[i] != left_quote)
				return (-1);
		}
		i++;
	}
	return (0);
}

char	*parser(char *line, t_state *private)
{
	while (verify_o_quote(line) != 0)
	{
		char	*newline;
		newline = readline("->");
		if (newline && strlen(newline) > 0)
		{
			line = strcjoin(line, '\n');
			line = strjoin(line, newline);
		}
	}
	tokenizer(line, private);
	print_list(private->tokens);
	return (line);
}
