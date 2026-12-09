#ifndef HEADER_H 
# define HEADER_H

# include <assert.h>
# include <sys/stat.h>
# include <stdio.h>
# include <stdlib.h>
# include <signal.h>
# include <stdbool.h>
# include <stdint.h>
# include <sys/stat.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <fcntl.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <errno.h>
# include <limits.h>
# include <unistd.h>
# include <pwd.h>

# define MAX_SIZE PATH_MAX * 2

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
	int				pos;
	struct s_list	*next;
} t_list;


/**
 * @brief Represents the enviromental variables
 *
 * Environment variable names used by the utilities in the Shell and Utilities volume of
 * POSIX.1-2017 consist solely of uppercase letters, digits, and the <underscore> ( '_' )
 * from the characters defined in Portable Character Set and do not begin with a digit 
 */
typedef struct	s_env
{
	char			*env_name;
	char			*env_value;
	struct s_env	*next;
}	t_env;

typedef struct	s_state
{
	t_list	*tokens;
	t_env	*env_table;
}	t_state;

// Enviroment Variables

void	start_env(t_env **env_table, char **envp);
t_env	*create_newenv(void *name, void *value);
t_env	*find_envtail(t_env *env_table);
void	addenv_back(t_env **head, t_env *newenv);
void	update_env_table(t_env **env_table, char *key, char *value);

void	print_env(t_env *env_table);
void	free_env(t_env *env_table);
t_env	*find_env(t_env *env_table, char *name);
int	check_env_exists(t_env *env_table, char *name);

// Builtins

// cd
void	builtin_cd(const char *path, t_env **env_table);
// pwd
void	builtin_pwd(t_env **env_table);

#endif
