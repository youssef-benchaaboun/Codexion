/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yoben-ch <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 16:59:00 by yoben-ch          #+#    #+#             */
/*   Updated: 2026/12/03 16:59:08 by yoben-ch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/codexion.h"

static int parse_positive(char *text, long long *value)
{
	long long	number;
	int			i;

	if (text == NULL || text[0] == '\0')
		return (0);
	number = 0;
	i = 0;
	while (text[i] != '\0')
	{
		if (text[i] < '0' || text[i] > '9')
			return (0);
		if (number > (LLONG_MAX - (text[i] - '0')) / 10)
			return (0);
		number = number * 10 + (text[i] - '0');
		i++;
	}
	if (number <= 0)
		return (0);
	*value = number;
	return (1);
}

static int set_numbers(char **argv, t_config *config)
{
	long long	values[7];
	int			i;

	i = 0;
	while (i < 7)
	{
		if (!parse_positive(argv[i + 1], &values[i]))
			return (0);
		i++;
	}
	if (values[0] > INT_MAX || values[5] > INT_MAX)
		return (0);
	config->coder_count = (int)values[0];
	config->time_to_burnout = values[1];
	config->time_to_compile = values[2];
	config->time_to_debug = values[3];
	config->time_to_refactor = values[4];
	config->required_compiles = (int)values[5];
	config->dongle_cooldown = values[6];
	return (1);
}

int parse_arguments(int argc, char **argv, t_config *config)
{
	if (argc != 9 || !set_numbers(argv, config))
		return (0);
	if (strcmp(argv[8], "fifo") == 0)
		config->scheduler = POLICY_FIFO;
	else if (strcmp(argv[8], "edf") == 0)
		config->scheduler = POLICY_EDF;
	else
		return (0);
	return (1);
}
