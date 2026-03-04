/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tgomez-f <tgomez-f@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 19:06:40 by tgomez-f          #+#    #+#             */
/*   Updated: 2025/12/09 13:14:41 by tgomez-f         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	size_t	len1;
	size_t	len2;
	char	*new;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	new = manage_mem(ALLOC, len1 + len2 + 1, NULL);
	ft_memcpy(new, s1, len1);
	ft_memcpy(new + len1, s2, len2);
	new[len1 + len2] = '\0';
	return (new);
}

char	*ft_strdup(const char *src)
{
	char	*s;
	int		i;

	if (!src)
		return (NULL);
	s = (char *)manage_mem(ALLOC, sizeof(char) * (ft_strlen(src) + 1), NULL);
	if (!s)
		return (NULL);
	i = 0;
	while (src[i])
	{
		s[i] = src[i];
		i++;
	}
	s[i] = 0;
	return (s);
}

char	*ft_strndup(const char *s, size_t n)
{
	size_t	len;
	char	*dup;

	len = 0;
	while (s[len] && len < n)
		len++;
	dup = manage_mem(ALLOC, len + 1, NULL);
	if (!dup)
		return (NULL);
	if (len > 0)
		ft_memcpy(dup, s, len);
	dup[len] = '\0';
	return (dup);
}

static int	handle_sign(char *str, int *sign)
{
	int	i;

	i = 0;
	*sign = 1;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			*sign = -1;
		i++;
	}
	return (i);
}

int	ft_isnumeric_exit(char *str, long long *result)
{
	long long	res;
	int			sign;
	int			i;

	res = 0;
	i = 0;
	*result = 0;
	if (!str || !str[0])
		return (0);
	i = handle_sign(str, &sign);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		if (res > 922337203685477580 || (res == 922337203685477580 && (str[i]
					- '0') > 7))
			return (0);
		res = res * 10 + (str[i++] - '0');
	}
	*result = res * sign;
	return (1);
}
