/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_isdigit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helauren <helauren@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/05/05 16:36:18 by helauren          #+#    #+#             */
/*   Updated: 2023/11/19 17:55:26 by helauren         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_isdigit(int c)
{
	if (c < '0' || c > '9')
	{
		return (0);
	}
	return (1);
}

// int main(void)
// {
//     printf("%d\n", ft_isdigit('8'));
//     printf("%d\n", ft_isdigit('7'));
//    printf("%d\n", ft_isdigit('a'));
// }
