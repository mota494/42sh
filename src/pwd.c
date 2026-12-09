#include "header.h"

extern char	current_working_dir[PATH_MAX];

void	builtin_pwd(t_env **env_table)
{
	int flag_p = 0;
	(void)env_table;

	if (!flag_p)
		printf("%s\n", current_working_dir);
	else{
		char buf[PATH_MAX];
		getcwd(buf, PATH_MAX);
		printf("%s\n", buf);
	}
}
