/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fatmdemi <fatmdemi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/01 21:00:00 by fatmdemi          #+#    #+#             */
/*   Updated: 2024/06/01 21:00:00 by fatmdemi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

static void	zoom_focus(t_app *app, double factor)
{
	double	center_re;
	double	center_im;
	double	width;
	double	height;

	if (factor <= 0.0)
		return ;
	width = (app->view.max_re - app->view.min_re) * factor;
	height = (app->view.max_im - app->view.min_im) * factor;
	center_re = (app->view.min_re + app->view.max_re) * 0.5;
	center_im = (app->view.min_im + app->view.max_im) * 0.5;
	app->view.min_re = center_re - width / 2.0;
	app->view.max_re = center_re + width / 2.0;
	app->view.min_im = center_im - height / 2.0;
	app->view.max_im = center_im + height / 2.0;
}

static void	move_view(t_app *app, int keycode)
{
	double	dx;
	double	dy;

	dx = (app->view.max_re - app->view.min_re) * 0.05;
	dy = (app->view.max_im - app->view.min_im) * 0.05;
	if (keycode == KEY_LEFT)
	{
		app->view.min_re -= dx;
		app->view.max_re -= dx;
	}
	if (keycode == KEY_RIGHT)
	{
		app->view.min_re += dx;
		app->view.max_re += dx;
	}
	if (keycode == KEY_DOWN)
	{
		app->view.min_im -= dy;
		app->view.max_im -= dy;
	}
	if (keycode == KEY_UP)
	{
		app->view.min_im += dy;
		app->view.max_im += dy;
	}
}

int	hook_mouse(int button, int x, int y, t_app *app)
{
	(void)x;
	(void)y;
	if (button == 4)
		zoom_focus(app, 0.8);
	else if (button == 5)
		zoom_focus(app, 1.25);
	else
		return (0);
	draw_fractal(app);
	return (0);
}

int	hook_key(int keycode, t_app *app)
{
	if (keycode == KEY_ESC)
		app_destroy(app, 0);
	move_view(app, keycode);
	if (keycode == KEY_COLOR)
		app->color_shift++;
	if (keycode == KEY_ITER_INC || keycode == KEY_ITER_INC_KP)
		app->max_iter += 10;
	if ((keycode == KEY_ITER_DEC || keycode == KEY_ITER_DEC_KP)
		&& app->max_iter > 20)
		app->max_iter -= 10;
	draw_fractal(app);
	return (0);
}

int	hook_close(t_app *app)
{
	return (app_destroy(app, 0));
}
