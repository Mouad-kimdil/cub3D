/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initialize_sprites.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hamza <hamza@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/22 00:03:31 by mkimdil           #+#    #+#             */
/*   Updated: 2025/02/22 17:26:25 by hamza            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3D_bonus.h"

void	initialize_action_sprites(t_cub *cub)
{
	generate_shot_paths(cub, "assets/textures/knife_shot/knife_shot", 37, 0);
	cub->shot[0].current_frame = 0;
	cub->shot[0].num_of_frames = 37;
	cub->shot[0].check = 0;
	generate_shot_paths(cub, "assets/textures/pistol_shot/pistol_shot_", 8, 1);
	cub->shot[1].current_frame = 0;
	cub->shot[1].num_of_frames = 8;
	cub->shot[1].check = 0;
	generate_reload_paths(cub, "assets/textures/reload/pistol_reload_", 37);
	cub->reload.current_frame = 0;
	cub->reload.num_of_frames = 37;
	cub->reload.check = 0;
	cub->reload.reload = 12;
}

void	initialize_weapon_sprites(t_cub *cub)
{
	gen_weapon_paths(cub, "assets/textures/knife_move/knife_move", 79, 0);
	cub->weapon[0].current_frame = 0;
	cub->weapon[0].frame_timer = 0;
	cub->weapon[0].num_of_frames = 79;
	cub->hands[0].path = ft_strdup("assets/textures/knife/knife.png");
	cub->hands[0].tr = 0;
	gen_weapon_paths(cub, "assets/textures/pistol_move/pistol_move_", 30, 1);
	cub->weapon[1].current_frame = 0;
	cub->weapon[1].frame_timer = 0;
	cub->weapon[1].num_of_frames = 30;
	cub->hands[1].path = ft_strdup("assets/textures/pistol/pistol.png");
	cub->hands[1].tr = 0;
	cub->sp = 1;
	cub->tr = 0;
	cub->animation = 0;
}

void	initialize_move_sprites(t_cub *cub)
{
	cub->game.path = ft_strdup("assets/textures/l_screen/loading_screen.png");
	gen_move_paths(cub, "assets/textures/knife_move1/knife_move1_", 21, 0);
	cub->move[0].current_frame = 0;
	cub->move[0].num_of_frames = 21;
	cub->move[0].tr = 0;
	cub->val = -1;
	gen_move_paths(cub, "assets/textures/pistol_move1/pistol_move1_", 17, 1);
	cub->move[1].current_frame = 0;
	cub->move[1].num_of_frames = 17;
	cub->move[1].tr = 0;
	cub->check = 0;
}

void	set_doors_path(t_cub *cub)
{
	cub->hidden_door_path[0] = "assets/textures/castle.png";
	cub->hidden_door_path[1] = "assets/doors/hidden_door.png";
	cub->hidden_door_path[2] = NULL;
	cub->doors_path[0] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[1] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[2] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[3] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[4] = "assets/doors/babnaslghiwan.png";
	cub->doors_path[5] = NULL;
	generate_sprite_paths(cub, "assets/textures/enemies/enemie_", 13);
	cub->close_hidden_png = mlx_load_png(cub->hidden_door_path[0]);
	cub->open_hidden_png = mlx_load_png(cub->hidden_door_path[1]);
	if (!cub->close_hidden_png || !cub->open_hidden_png)
		ft_error(cub, 1);
}

void	initialize_sprites(t_cub *cub)
{
	initialize_weapon_sprites(cub);
	initialize_move_sprites(cub);
	initialize_action_sprites(cub);
	load_textures(cub);
	build_doors(cub);
	// printf("------------------\n");
	// for (t_doors *tmp = cub->doors;tmp ; tmp = tmp->next)
	// {
	// 	printf("%s -- %f\n", tmp->type == SPRITE ? "sprite" : "door", tmp->distance);
	// }
	// printf("------------------\n");
	// pause();
}
