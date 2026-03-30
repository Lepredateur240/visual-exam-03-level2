/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   powerset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masenche <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/30 15:35:34 by masenche          #+#    #+#             */
/*   Updated: 2026/03/30 16:49:50 by masenche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void find_combinations(int *set, int size, int target, int index, int *temp, int temp_size)
{
	// On ne vérifie le résultat que lorsqu'on a parcouru TOUT le tableau.
	// Ça permet de gérer correctement les '0' et les nombres négatifs.
	if (index == size)
	{
		if (target == 0)
		{
			for (int i = 0; i < temp_size; i++)
				printf("%d%s", temp[i], (i == temp_size - 1) ? "" : " ");
			printf("\n");
		}
		return;
	}
	// OPTION 1 : On inclut l'élément actuel
	temp[temp_size] = set[index];
	find_combinations(set, size, target - set[index], index + 1, temp, temp_size + 1);
	// OPTION 2 : On n'inclut pas l'élément actuel
	find_combinations(set, size, target, index + 1, temp, temp_size);
}

int main(int argc, char **argv)
{
	// Le Test 7 attend un échec s'il n'y a pas d'arguments ou juste la cible (argc < 3).
	// Il faut renvoyer 1 pour signaler l'erreur au script bash.
	if (argc < 3)
		return 1;
	int target_sum = atoi(argv[1]);
	int set_size = argc - 2;
	int *set = malloc(sizeof(int) * set_size);
	int *temp = malloc(sizeof(int) * set_size);
	if (!set || !temp)
		return 1; // Ou exit(1), les deux fonctionnent pour l'erreur de malloc
	for (int i = 0; i < set_size; i++)
		set[i] = atoi(argv[i + 2]);
	// Lancement de la récursion
	find_combinations(set, set_size, target_sum, 0, temp, 0);
	free(set);
	free(temp);
	return 0;
}