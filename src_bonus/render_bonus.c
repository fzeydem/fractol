/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol_bonus.h"

static t_complex	pixel_to_complex(t_view *view, int x, int y)
{
	t_complex	point;
	double		re_span;
	double		im_span;

	re_span = view->max_re - view->min_re;
	im_span = view->max_im - view->min_im;
	point.re = view->min_re + re_span * ((double)x / (double)WIDTH);
	point.im = view->max_im - im_span * ((double)y / (double)HEIGHT);
	return (point);
}

static int	select_iter(t_app *app, t_complex point)
{
	if (app->type == FRACT_MANDEL)
		return (mandelbrot_iter(point, app->max_iter));
	if (app->type == FRACT_JULIA)
		return (julia_iter(point, app->julia, app->max_iter));
	if (app->type == FRACT_BURNING)
		return (burning_ship_iter(point, app->max_iter));
	return (app->max_iter);
}

void	set_default_view(t_app *app)
{
	app->view.min_re = -2.0;
	app->view.max_re = 1.0;
	app->view.min_im = -1.2;
	app->view.max_im = 1.2;
}

void	draw_fractal(t_app *app)
{
	int			x;
	int			y;
	int			iter;
	t_complex	point;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			point = pixel_to_complex(&app->view, x, y);
			iter = select_iter(app, point);
			put_pixel(&app->img, x, y,
				color_from_iter(iter, app->max_iter, app->color_shift));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(app->mlx, app->win, app->img.img, 0, 0);
}
