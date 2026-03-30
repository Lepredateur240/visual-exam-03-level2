/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   n_queen.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: masenche <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 13:32:09 by masenche          #+#    #+#             */
/*   Updated: 2026/03/30 16:48:26 by masenche         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

int is_safe(int *board, int col, int row)
{
	int i = 0;
	while (i < col)
	{
		int prev_row = board[i];
		int col_diff = col - i;

		if (prev_row == row || 
			prev_row - row == col_diff || 
			row - prev_row == col_diff)
			return 0;
		i++;
	}
	return 1;
}

void solve(int *board, int col, int n)
{
	if (col == n)
	{
		int i = 0;
		while (i < n)
		{
			fprintf(stdout, "%d", board[i]);
			if (i < n - 1)
				fprintf(stdout, " ");
			i++;
		}
		fprintf(stdout, "\n");
		return;
	}
	int row = 0;
	while (row < n)
	{
		if (is_safe(board, col, row))
		{
			board[col] = row;
			solve(board, col + 1, n);
		}
		row++;
	}
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return 0;   
	int n = atoi(argv[1]);
	if (n <= 0)
		return 0; 
	int *board = calloc(n, sizeof(int));
	if (!board)
		return 1;
	solve(board, 0, n);
	free(board);
	return 0;
}