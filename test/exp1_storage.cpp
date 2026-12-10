/*
#define COARSE_VX {
	0, 22,
	int vx = p.vx.round();
	if (vx < -2) {
		return vx + 12;
	} else if (vx < 3) {
		return 10;
	} else {
		return vx + 8;
	},
	if (c < 10) {
		p.vx = c - 12;
	} else if (c == 10) {
		p.vx = 0;
	} else {
		p.vx = c - 8;
	}
}

#define FINE_VX -25, 26, return p.vx.twiceValue, p.vx = div2(c)

#define WALL_COUNT 0, 3, return p.wall_count, p.wall_count = c

#define DUCK_UPWARP {
	0, 42,
	if (p.vy < 0) {
		return 1;
	} else if (p.right_edge || p.left_edge) {
		int d = dUp(p.right_edge? p.lx : p.rx, p._y);
		if (d > 1 && d <= 101) {
			return 2 + (p._x - p.oldX).truncate() + 19;
		} else {
			return 1;
		}
	},
	if (c == 1) {
		p.vy = -1;
	} else if (c > 1) {
		int oldXDisplacement = c - 2 - 19;
		p.anim = STAND;
		p._x -= oldXDisplacement;
		p.calculateDistance(false);
		p._x += oldXDisplacement;
		p.anim = DUCK;
	}
}

AND (
	40, level_height, return p._y, p._y = c,
	0, level_width*2, return p._x.twiceValue, p._x = div2(c),
	0, customSize, return p.custom, p.custom = c,
	0, 2, return p.hit, p.hit = c,
	0, 2, return p.dir, p.dir = c,
	OR (
		p.state == STAND, p.state = STAND,
		AND (
			COARSE_VX,
			WALL_COUNT
		),
		p.state == DUCK, p.state = DUCK,
		AND (
			COARSE_VX,
			DUCK_UPWARP,
			WALL_COUNT
		),
		p.state == WALK, p.state = WALK,
		AND (
			FINE_VX,
			0, 2, return p.vy < 0, p.vy = -c,
			WALL_COUNT
		),
		p.state == JUMP, p.state = JUMP,
		AND (
			FINE_VX,
			-16, 12, return min(p.vy, 11), p.vy = c,
			WALL_COUNT
		),
		p.state == FALL, p.state = FALL,
		OR (
			p.anim == WALL && p.vy < 2, p.anim = WALL,
			AND (
				0, 4, return min(abs(p.vx.twiceValue), 3),
				p.vx = div2(c);
				if (p.vx == 1_5) p.vx = 2;
				p.vx *= -1 + 2*p.dir,
				
				0, 2, return p.vy, p.vy = p.fall_anim_count = c
			)
			true,
			AND (
				FINE_VX,
				OR (
					animAccuracy, false,
					OR (
						p.vy < 2, false,
						AND (
							0, 2, return p.vy, p.vy = p.fall_anim_count = c,
							0, 2, return p.animDir, p.animDir = static_cast<Dir> c;
							0, 2, return p.anim == WALK, p.anim = c? WALK : STAND;
						),
						true,
						2, 12, return min(p.vy, 11), p.vy = c
					),
					true,
					0, 12, return min(p.vy, 11), p.vy = c
				),
				WALL_COUNT
			)
		),
		p.state == WALL, p.state = WALL
		AND (
			-25, 25,
			if (p.left_edge) {
				return p.rx.truncate() - p._x.round();
			} else if (p.right_edge) {
				return p.lx.truncate() - p._x.round();
			} else {
				return p._x.truncate() - p._x.round();
			},
			p.left_edge = true;
			p.rx = c + p._x.round(),
			
			0, 5, return p.fall_count, p.fall_count = c
		)
	)
)

*/
