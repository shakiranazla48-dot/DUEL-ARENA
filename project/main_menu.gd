
extends Control

@onready var menu_animation: AnimationPlayer = $MenuAnimation
@onready var player1_robot: Label = $Player1Robot
@onready var player2_robot: Label = $Player2Robot

@onready var background: Control = $Background
@onready var title: Control = $Title
@onready var play_button: Control = $PlayButton
@onready var how_button: Control = $HowToPlayButton
@onready var exit_button: Control = $ExitButton
@onready var player1_name: Control = $Player1Name
@onready var player2_name: Control = $Player2Name
@onready var top_line: Control = $TopNeonLine
@onready var bottom_line: Control = $BottomNeonLine

var menu_tween: Tween


func _ready():
	anchors_preset = PRESET_FULL_RECT
	set_anchors_and_offsets_preset(PRESET_FULL_RECT)

	get_viewport().size_changed.connect(_on_viewport_size_changed)

	menu_animation.play("NeonPulse")

	_on_viewport_size_changed()

	floating_animation(player1_robot, 0.0)
	floating_animation(player2_robot, 1.0)


func _on_viewport_size_changed():
	var screen_size = get_viewport_rect().size
	var center_x = screen_size.x / 2.0
	var center_y = screen_size.y / 2.0

	# BACKGROUND
	background.set_anchors_and_offsets_preset(PRESET_FULL_RECT)

	# TITLE
	title.position = Vector2(center_x - title.size.x / 2.0, screen_size.y * 0.12)

	# MAIN BUTTONS
	var button_width = 260.0
	var button_height = 55.0
	var button_gap = 15.0
	var button_x = center_x - button_width / 2.0
	var button_start_y = center_y - 20.0

	play_button.size = Vector2(button_width, button_height)
	how_button.size = Vector2(button_width, button_height)
	exit_button.size = Vector2(button_width, button_height)

	play_button.position = Vector2(button_x, button_start_y)
	how_button.position = Vector2(button_x, button_start_y + button_height + button_gap)
	exit_button.position = Vector2(button_x, button_start_y + (button_height + button_gap) * 2.0)

	# ROBOT DISPLAY
	player1_robot.position = Vector2(screen_size.x * 0.20 - player1_robot.size.x / 2.0, center_y - 30.0)
	player2_robot.position = Vector2(screen_size.x * 0.80 - player2_robot.size.x / 2.0, center_y - 30.0)

	# PLAYER NAMES
	player1_name.position = Vector2(screen_size.x * 0.20 - player1_name.size.x / 2.0, center_y + 100.0)
	player2_name.position = Vector2(screen_size.x * 0.80 - player2_name.size.x / 2.0, center_y + 100.0)

	# NEON LINES
	top_line.position.x = 0
	top_line.position.y = 20
	top_line.size.x = screen_size.x

	bottom_line.position.x = 0
	bottom_line.position.y = screen_size.y - bottom_line.size.y - 20
	bottom_line.size.x = screen_size.x


func floating_animation(robot: Control, delay: float):
	await get_tree().create_timer(delay).timeout

	var tween = create_tween()
	tween.set_loops()

	tween.tween_property(
		robot,
		"position:y",
		robot.position.y - 20.0,
		1.2
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)

	tween.tween_property(
		robot,
		"position:y",
		robot.position.y,
		1.2
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)


func _on_play_button_pressed():
	get_tree().change_scene_to_file("res://scenes/game.tscn")


func _on_how_to_play_button_pressed():
	print("========== HOW TO PLAY ==========")
	print("PLAYER 1: WASD + F")
	print("PLAYER 2: ARROWS + ENTER")
	print("Ambil Health Orb untuk memulihkan HP.")
	print("Ambil Shield Orb untuk perlindungan.")
	print("Kalahkan lawan sebelum waktu habis!")


func _on_exit_button_pressed():
	get_tree().quit()
