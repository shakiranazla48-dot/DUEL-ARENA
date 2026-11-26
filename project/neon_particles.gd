
extends Node2D

const PARTICLE_COUNT = 85
const SCREEN_WIDTH = 1000.0
const SCREEN_HEIGHT = 600.0

var particles: Array = []
var rng = RandomNumberGenerator.new()

var cyan_color = Color("#31DFFF")
var pink_color = Color("#FF4FA3")


func _ready():
	rng.randomize()

	for i in range(PARTICLE_COUNT):
		create_particle(
			rng.randf_range(0.0, SCREEN_WIDTH),
			rng.randf_range(0.0, SCREEN_HEIGHT),
			i
		)


func create_particle(x: float, y: float, index: int):
	var particle_color = cyan_color if index % 2 == 0 else pink_color

	particles.append({
		"position": Vector2(x, y),
		"speed": rng.randf_range(18.0, 48.0),
		"size": rng.randf_range(1.5, 3.5),
		"color": particle_color,
		"alpha": rng.randf_range(0.4, 0.9),
		"phase": rng.randf_range(0.0, 6.28),
		"drift": rng.randf_range(8.0, 20.0)
	})


func _process(delta):
	for particle in particles:
		var pos: Vector2 = particle["position"]

		pos.y -= particle["speed"] * delta

		pos.x += sin(
			pos.y * 0.012 + particle["phase"]
		) * particle["drift"] * delta

		if pos.y < -15.0:
			pos.y = SCREEN_HEIGHT + 10.0
			pos.x = rng.randf_range(0.0, SCREEN_WIDTH)

		if pos.x < -10.0:
			pos.x = SCREEN_WIDTH + 10.0
		elif pos.x > SCREEN_WIDTH + 10.0:
			pos.x = -10.0

		particle["position"] = pos

	queue_redraw()


func _draw():
	for particle in particles:
		var pos: Vector2 = particle["position"]
		var particle_size: float = particle["size"]
		var base_color: Color = particle["color"]
		var alpha: float = particle["alpha"]

		# Cahaya neon paling luar
		var outer_glow = Color(
			base_color.r,
			base_color.g,
			base_color.b,
			alpha * 0.07
		)

		draw_circle(
			pos,
			particle_size * 7.0,
			outer_glow
		)

		# Cahaya neon tengah
		var middle_glow = Color(
			base_color.r,
			base_color.g,
			base_color.b,
			alpha * 0.18
		)

		draw_circle(
			pos,
			particle_size * 4.0,
			middle_glow
		)

		# Cahaya dekat inti
		var inner_glow = Color(
			base_color.r,
			base_color.g,
			base_color.b,
			alpha * 0.4
		)

		draw_circle(
			pos,
			particle_size * 2.0,
			inner_glow
		)

		# Inti partikel neon
		var core_color = Color(
			base_color.r,
			base_color.g,
			base_color.b,
			alpha
		)

		draw_circle(
			pos,
			particle_size,
			core_color
		)

		# Titik putih kecil di tengah
		draw_circle(
			pos,
			particle_size * 0.35,
			Color(1.0, 1.0, 1.0, alpha * 0.8)
		)
