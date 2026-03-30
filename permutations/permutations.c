/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   permutations.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masenche <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 15:35:58 by masenche          #+#    #+#             */
/*   Updated: 2026/03/30 16:48:56 by masenche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
int get_length(char *str)
{
	int len = 0;
	while (str[len])
		len++;
	return (len);
}

void sort_string(char *str, int len)
{
	int i = 0;
	int j;
	char temp;

	while (i < len - 1)
	{
		j = i + 1;
		while (j < len)
		{
			if (str[i] > str[j])
			{
				temp = str[i];
				str[i] = str[j];
				str[j] = temp;
			}
			j++;
		}
		i++;
	}
}

void rotate_right(char *str, int target, int index)
{
	char moving_char = str[index];
	int i = index;
	while (i > target)
	{
		str[i] = str[i - 1];
		i--;
	}
	str[target] = moving_char;
}

void rotate_left(char *str, int target, int index)
{
	char moving_char = str[target];
	int i = target;
	while (i < index)
	{
		str[i] = str[i + 1];
		i++;
	}
	str[index] = moving_char;
}

void solve_permutations(char *str, int start, int end)
{
	if (start == end)
	{
		// puts ajoute automatiquement le \n final
		puts(str);
		return;
	}

	int i = start;
	while (i <= end)
	{
		rotate_right(str, start, i);
		solve_permutations(str, start + 1, end);
		rotate_left(str, start, i);
		i++;
	}
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return (1);
	int len = get_length(argv[1]);
	char *str_copy = malloc(len + 1);
	if (!str_copy)
		return (1);
	// Copie manuelle
	int i = 0;
	while (i < len)
	{
		str_copy[i] = argv[1][i];
		i++;
	}
	str_copy[len] = '\0'; // Assure que la chaîne est bien terminée pour puts
	sort_string(str_copy, len);
	solve_permutations(str_copy, 0, len - 1);
	free(str_copy);
	return (0);
}
