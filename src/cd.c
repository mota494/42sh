#include "header.h"

# define ABSPATH 1
# define DOT 2
# define DOT_DOT 3

// TODO: should or not have a <slash> in the end?
// I'll say yes
extern char	current_working_dir[PATH_MAX];

int	type_of_absolute;

// TODO: need to change the location of this function
char	*strjoin(char *first, char *second){
	char	*toret;

	toret = calloc(strlen(first) + strlen(second) + 1, sizeof(char *));
	strcat(toret, first);
	strcat(toret, second);
	return toret;
}

int		is_dot(char *string){
	if (string[0] == '.' && (string[1] == '/' || string[1] == '\0'))
		return DOT;
	if (string[0] == '.' && string[1] == '.' && (string[2] == '/' || string[2] == '\0'))
		return DOT_DOT;
	return 0;
}

char	*canonical_form(char *string){
	char *new_string = NULL;
	char temp_string[MAX_SIZE];
	int i = 0;
	int skip = 0;

	int j = 0;
	while (string[i]){
		if (string[i] == '/'){
			if (skip == 0)
				temp_string[j++] = string[i];
			i++;
			while (string[i] == '/')
				i++;
			skip = is_dot(&string[i]);
			if (skip == DOT_DOT){
				struct stat *exist = malloc(sizeof(struct stat));
				temp_string[j] = '\0';
				if (stat(temp_string, exist) == -1){
					free(exist);
					// TODO: put the error message and errno
					free(string);
					return NULL;
				}
				free(exist);
				temp_string[--j] = '\0';
				while (temp_string[j] != '/')
					temp_string[j--] = '\0';
				j++;
			}
			continue;
		}
		if (skip){
			i++;
			continue;
		}
		else{
			temp_string[j++] = string[i++];
		}
	}
	temp_string[j] = '\0';

	new_string = calloc(strlen(temp_string), sizeof(char *));
	i = 0;
	while (temp_string[i]){
		new_string[i] = temp_string[i];
		i++;
	}
	new_string[j] = '\0';
	free(string);
	return	(new_string);
}


//TODO: fix this part error on receiving just . and ..
int		absolute_path(const char *path){
	if (path[0] == '/')
		return ABSPATH;
	if (path[0] == '.' && (path[1] == '/' || path[1] == '\0'))
		return DOT;
	if (path[0] == '.' && path[1] == '.' && (path[2] == '/' || path[2] == '\0'))
		return DOT_DOT;
	
	return 0;
}

char	*make_absolute_path(const char *path)
{
	char	*absolute_path;

	absolute_path = malloc(strlen(current_working_dir) + strlen(path) + 2);
	absolute_path = strcpy(absolute_path, current_working_dir);
	strcat(absolute_path, path);
	return absolute_path;
}

/*
 * TODO: parse the path ; change the arguments order ; need to receive flags
 * PWD only updates if it exists, OLDPWD only updates if PWD exists
 *
 */
void	builtin_cd(const char *path, t_env **env_table)
{
	int		status;
	t_env	*tmp;
	char	*curpath = NULL;
	char	*privileged_path;
	char	*temp_path;
	int		flag_p = 1; // temporary active since we still dont have the flags struct
	int		flag_e = 1; // temporary active since we still dont have the flags struct

	// Step 1 and 2
	if (!path){
		tmp = find_env(*env_table, "HOME");

		// TODO: implementation defined -> we can do whatever we want in here
		// Ideas either error message or just go HOME even without the HOME variable or anything else
		if (!tmp){
			return;
		}

		
		if (tmp->env_value)
		{
			curpath = calloc(strlen(tmp->env_value) + 1, sizeof(char *));
			memcpy(curpath, tmp->env_value, strlen(tmp->env_value));
		}
	}


	
	// make absolute_path return different values for '/'   '.'   '..'
	// Step 3 and 4
	else if ((type_of_absolute = absolute_path(path))){
		// still need to check if '.' and '..' so i can change directly with current_working_dir
		curpath = calloc(strlen(path) + 1, sizeof(char *));
		if (type_of_absolute == ABSPATH){
			memcpy(curpath, path, strlen(path));
		}
		// if '.' or './' do nothing
		if (type_of_absolute == DOT){
			memcpy(curpath, path, strlen(path));			
		}
		if (type_of_absolute == DOT_DOT){
			memcpy(curpath, path, strlen(path));
		}		
	}


	// step 5
	else if ((tmp = find_env(*env_table, "CDPATH"))){
		if (tmp->env_value){
			privileged_path = strtok(tmp->env_value, " : ");
			while (privileged_path != NULL){
				char *privi_copy = NULL;
				if (privileged_path[strlen(privileged_path) - 1] != '/'){
					printf("why here: %d\n", privileged_path[strlen(privileged_path) - 1]);
					// new join -> join various strings
					privi_copy = strjoin(privileged_path, "/");
				}
				else {
					privi_copy = calloc(strlen(privileged_path) + 1, sizeof(char *));
					strcpy(privi_copy, privileged_path);
				}
				// need to check if privileged_path + path exists if not go to next one
				temp_path = strjoin(privi_copy, (char *)path);
				struct stat *exist = malloc(sizeof(struct stat));
				if (stat(temp_path, exist) == 0){
					free(exist);
					free(privi_copy);
					flag_p = 0;
					break;
				}
				free(temp_path);
				free(exist);
				free(privi_copy);
				temp_path = NULL;
				privileged_path = strtok(NULL, " : ");
			}
		}
		else{
			temp_path = calloc(strlen("./") + 1, sizeof(char *));
			struct stat *exist = malloc(sizeof(struct stat));
			if (stat(temp_path, exist) != 0){
				free(temp_path);
			}
			free(exist);
		}
		

		// set curpath to the concat of the privileged_path + 
		if (temp_path){
			curpath = calloc(strlen(temp_path) + 1, sizeof(char *));
			memcpy(curpath, temp_path, strlen(temp_path));
			free(temp_path);
		}
	}

	// step 6
	if (!curpath){
		curpath = calloc(strlen(path) + 1, sizeof(char *));
		memcpy(curpath, path, strlen(path));	
	}
	printf("STEP 6: %s\n", curpath);

	// step 7
	if (curpath[0] != '/' && !flag_p){
		char *copy = NULL;
		copy = calloc(strlen(curpath) + 1, sizeof(char *));
		memcpy(copy, curpath, strlen(curpath));
		free(curpath);
		curpath = make_absolute_path(copy);
		free(copy);
	}
	printf("STEP 7: %s\n", curpath);


	// step 8
	if (!flag_p){
		curpath = canonical_form(curpath);
		if (curpath == NULL){
			//TODO: error message in here path does not exist
			return;
		}
		printf("STEP 8: %s\n", curpath);
	}

	// step 9
	// check curpath size
	if (!flag_p){
		if (strlen(curpath) > PATH_MAX + 1){
			// TODO: error message and errno
			free(curpath);
			return ;
		}
	}

	// if the -P was provided current_working_dir and PWD will be set to the getcwd() output and not what i received

	// step 10
	//need to change this later to a change_dir function that will call chdir, but it will parse all curpath, removing the './' and "../"
	status = chdir(curpath);


	
	if (status == -1){
		// TODO: missing error message
		printf("ERROR\n");
		errno = status;
	}
	else if (status == 0){
		// need first to check if PWD exists
		// I'll create PWD if not existent, meaning PWD and OLDPWD will always exist
		if (check_env_exists(*env_table, "PWD")){
			// TODO: check if -P flag was provided
			if (flag_p){
				char buf[PATH_MAX];
				char *getcwd_return = getcwd(buf, PATH_MAX);
				if (getcwd_return != NULL)
					update_env_table(env_table, "PWD", buf);
				else if (flag_e){
					errno = 1;
				}
					
			}
			else
				update_env_table(env_table, "PWD", curpath);
		}
		else{
			if (flag_p){
				char buf[PATH_MAX];
				char *getcwd_return = getcwd(buf, PATH_MAX);
				if (getcwd_return != NULL){
					t_env *newenv = create_newenv("PWD", buf);
					addenv_back(env_table, newenv);
				}
				else if (flag_e)
					errno = 1;
			}
			else{
				t_env *newenv = create_newenv("PWD", curpath);
				addenv_back(env_table, newenv);
			}
		}
		if (check_env_exists(*env_table, "OLDPWD")){
			update_env_table(env_table, "OLDPWD", current_working_dir);
		}
		else{
			t_env *newenv = create_newenv("OLDPWD", current_working_dir);
			addenv_back(env_table, newenv);
		}
		strcpy(current_working_dir, curpath);

	}
	free(curpath);
}
