#ifndef HEADER_H 
# define HEADER_H

# include <assert.h>
# include <sys/stat.h>
# include <stdio.h>
#include <string.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <stdlib.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <errno.h>
# include <signal.h>
# include <stdbool.h>
# include <limits.h>
# include <unistd.h>

#define SPC 32
#define SINGLE_QUOTE 39
#define DOUBLE_QUOTE 34

typedef enum e_types
{
	string,
	pipes, // |
	command,
	builtin,
	control, // ; && ||
	redirect, // < > << >> >& <& can be precedeed by digits
	file,
	folder,
	error,
}	t_types;

typedef struct s_list
{
	char			*content;
	t_types			type;
	struct s_list	*next;
} t_list;

typedef struct	s_env
{
	char			*env_key;
	char			*env_value;
	int				passable;
	struct s_env	*next;
}	t_env;

typedef struct	s_state
{
	t_list	*tokens;
	t_env	*env_table;
	FILE	*hist_file;
}	t_state;

/* === main.c === */
void	print_list(t_list *tokens);

/* === utils.c === */
t_list	*new_token(char	*content);
void	initialize(t_state *private, char **envp);
char	*strcjoin(char *str1, char car); //adds a "car" character to str1, frees the str1 and returns a new string
char	*strjoin(char *str1, char *str2); //adds str2 to str1, frees both strings and returns a new string
int		check_for_expandable(char *str); //verifies if there's any $ or ~ on the str
char	*strdup_cut(char *str, char c); //returns a new alloc string that's equal to the *str untill it reaches the char c
void	print_list(t_list *tokens); //prints the list for the tokens
void	print_env(t_env *env_table); //prints the env table
int		is_quote(char c); //checks if C is a quote, if it is returns either 34 or 39 depending on the quote, if it's not a quote returns -1

/* === env_table.c === */
t_env	*add_env_token(char *content);

/* === parser.c === */
char	*parser(char *line, t_state *private);

#endif
