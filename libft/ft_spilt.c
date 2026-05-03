#include "libft.h"

static int	count_words(char const *s, char c)
{
	int	count = 0;
	int	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*word_dup(char const *s, int start, int finish)
{
	char	*word = malloc((finish - start + 1) * sizeof(char));
	if (!word) return (NULL);
	int i = 0;
	while (start < finish)
		word[i++] = s[start++];
	word[i] = '\0';
	return (word);
}

char	**ft_split(char const *s, char c)
{
	if (!s) return (NULL);
	char **split = malloc((count_words(s, c) + 1) * sizeof(char *));
	if (!split) return (NULL);
	int i = 0, j = 0, index = -1;
	size_t len = ft_strlen(s);
	while (i <= (int)len)
	{
		if (s[i] != c && index < 0) index = i;
		else if ((s[i] == c || i == (int)len) && index >= 0)
		{
			split[j++] = word_dup(s, index, i);
			index = -1;
		}
		i++;
	}
	split[j] = NULL;
	return (split);
}
