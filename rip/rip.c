/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rip.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masenche <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 16:50:00 by masenche          #+#    #+#             */
/*   Updated: 2026/03/30 16:50:31 by masenche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Vérifie si la chaîne est équilibrée en ignorant les espaces
int is_valid(char *str)
{
	int balance = 0;
	for (int i = 0; str[i]; i++)
	{
		if (str[i] == ' ') continue;
		if (str[i] == '(') balance++;
		else if (str[i] == ')') balance--;
		if (balance < 0) return 0;
	}
	return (balance == 0);
}

// Empêche d'afficher deux fois exactement la même configuration (avec espaces au même endroit)
void print_if_unique(char *str)
{
	static char *printed[4096];
	static int count = 0;

	for (int i = 0; i < count; i++)
	{
		if (strcmp(printed[i], str) == 0)
			return;
	}
	printed[count] = malloc(strlen(str) + 1);
	strcpy(printed[count], str);
	count++;
	puts(str); // Affiche la chaîne avec les espaces (ce que le testeur attend)
}

void backtrack(char *str, int start, int open_to_rem, int close_to_rem)
{
	// Si on a retiré le bon nombre, on vérifie la validité
	if (open_to_rem == 0 && close_to_rem == 0)
	{
		if (is_valid(str))
			print_if_unique(str);
		return;
	}
	for (int i = start; str[i]; i++)
	{
		if (str[i] == ' ') continue; // Ignorer ceux déjà "supprimés"
		// On sauvegarde le caractère actuel
		char current_char = str[i];

		// Tenter de supprimer une parenthèse fermante
		if (close_to_rem > 0 && current_char == ')')
		{
			str[i] = ' '; // Remplacement par un espace
			backtrack(str, i + 1, open_to_rem, close_to_rem - 1);
			str[i] = current_char; // Backtrack
		}
		// Tenter de supprimer une parenthèse ouvrante
		else if (open_to_rem > 0 && current_char == '(')
		{
			str[i] = ' '; // Remplacement par un espace
			backtrack(str, i + 1, open_to_rem - 1, close_to_rem);
			str[i] = current_char; // Backtrack
		}
	}
}

void solve_rip(char *str)
{
	int open = 0;
	int close = 0;

	// Calcul du minimum à "retirer" (remplacer par des espaces)
	for (int i = 0; str[i]; i++)
	{
		if (str[i] == '(')
			open++;
		else if (str[i] == ')')
		{
			if (open > 0) open--;
			else close++;
		}
	}
	// Si la chaîne d'origine est vide ou ne nécessite aucune modification
	if (open == 0 && close == 0)
	{
		if (is_valid(str))
			puts(str);
		return;
	}
	// On travaille sur une copie pour pouvoir la modifier sans risquer de segfault si argv est en lecture seule
	char *copy = malloc(strlen(str) + 1);
	strcpy(copy, str);
	backtrack(copy, 0, open, close);
	free(copy);
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return 1;
	// Si la string est vide (Test 5)
	if (argv[1][0] == '\0')
		return 1;
	// Vérifier les caractères valides
	int i = 0;
	while (argv[1][i])
	{
		if (argv[1][i] != '(' && argv[1][i] != ')')
			return 1;
		i++;
	}
	solve_rip(argv[1]);
	return 0;
}