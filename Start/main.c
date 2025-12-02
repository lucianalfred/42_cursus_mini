#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "minilibx/mlx.h"

#define WIDTH 800
#define HEIGHT 800

typedef struct s_mlx_object {
    void *mlx;
    void *win;
} t_mlx_object;

int close_window(t_mlx_object *mlx_object)
{
    mlx_destroy_window(mlx_object->mlx, mlx_object->win);
    mlx_destroy_display(mlx_object->mlx);
    free(mlx_object->mlx);
    exit(0);
    return (0);
}

int key_hook(int keycode, t_mlx_object *mlx_object)
{
    if (keycode == 0xFF1B) 
        close_window(mlx_object);
    return (0);
}

int mouse_hook(int button,t_mlx_object *mlx_object)
{
    static int mouse_roll = 0;

    (void)mlx_object;
    
    if (button == 4 || button == 5)
    {
        mouse_roll++;
        if (button == 4)
            printf("Mouse wheel up - rolling time: %d\n", mouse_roll);
        else
            printf("Mouse wheel down - rolling time: %d\n", mouse_roll);
    }
    return (0);
}

int main(void)
{
    t_mlx_object mlx_object;

    mlx_object.mlx = mlx_init();
    if (!mlx_object.mlx)
        return (1);
    
    mlx_object.win = mlx_new_window(mlx_object.mlx, WIDTH, HEIGHT, "MLX Window");
    if (!mlx_object.win)
    {
        free(mlx_object.mlx);
        return (1);
    }
    
    // Configurar hooks
    mlx_hook(mlx_object.win, 17, 0, close_window, &mlx_object); 
    mlx_hook(mlx_object.win, 2, 1L<<0, key_hook, &mlx_object);
    mlx_mouse_hook(mlx_object.win, mouse_hook, &mlx_object);
    
    mlx_loop(mlx_object.mlx);
    return (0);
}