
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

var instructions_overlay: Control
var start_after_instructions := false
var instructions_visible := false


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

	background.set_anchors_and_offsets_preset(PRESET_FULL_RECT)

	title.position = Vector2(
		center_x - title.size.x / 2.0,
		screen_size.y * 0.12
	)

	var button_width = 260.0
	var button_height = 55.0
	var button_gap = 15.0
	var button_x = center_x - button_width / 2.0
	var button_start_y = center_y - 20.0

	play_button.size = Vector2(button_width, button_height)
	how_button.size = Vector2(button_width, button_height)
	exit_button.size = Vector2(button_width, button_height)

	play_button.position = Vector2(button_x, button_start_y)
	how_button.position = Vector2(
		button_x, button_start_y + button_height + button_gap
	)
	exit_button.position = Vector2(
		button_x, button_start_y + (button_height + button_gap) * 2.0
	)

	player1_robot.position = Vector2(
		screen_size.x * 0.20 - player1_robot.size.x / 2.0,
		center_y - 30.0
	)
	player2_robot.position = Vector2(
		screen_size.x * 0.80 - player2_robot.size.x / 2.0,
		center_y - 30.0
	)

	player1_name.position = Vector2(
		screen_size.x * 0.20 - player1_name.size.x / 2.0,
		center_y + 100.0
	)
	player2_name.position = Vector2(
		screen_size.x * 0.80 - player2_name.size.x / 2.0,
		center_y + 100.0
	)

	top_line.position = Vector2(0, 20)
	top_line.size.x = screen_size.x

	bottom_line.position = Vector2(
		0, screen_size.y - bottom_line.size.y - 20
	)
	bottom_line.size.x = screen_size.x


func floating_animation(robot: Control, delay: float):
	await get_tree().create_timer(delay).timeout

	var tween = create_tween()
	tween.set_loops()

	tween.tween_property(
		robot, "position:y", robot.position.y - 20.0, 1.2
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)

	tween.tween_property(
		robot, "position:y", robot.position.y, 1.2
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)


func _on_play_button_pressed():
	show_instructions(true)


func _on_how_to_play_button_pressed():
	show_instructions(false)


func show_instructions(start_game: bool):
	if instructions_visible:
		return

	start_after_instructions = start_game
	instructions_visible = true

	instructions_overlay = Control.new()
	instructions_overlay.name = "InstructionsOverlay"
	instructions_overlay.set_anchors_and_offsets_preset(PRESET_FULL_RECT)
	instructions_overlay.mouse_filter = Control.MOUSE_FILTER_STOP
	instructions_overlay.z_index = 100
	add_child(instructions_overlay)

	# Latar gelap transparan
	var dim = ColorRect.new()
	dim.set_anchors_and_offsets_preset(PRESET_FULL_RECT)
	dim.color = Color(0.0, 0.015, 0.06, 0.88)
	dim.mouse_filter = Control.MOUSE_FILTER_STOP
	instructions_overlay.add_child(dim)

	# Panel utama
	var panel = PanelContainer.new()
	panel.name = "InstructionsPanel"
	panel.custom_minimum_size = Vector2(700, 400)
	panel.set_anchors_preset(Control.PRESET_CENTER)
	panel.size = Vector2(700, 400)
	panel.position = -panel.size / 2.0

	var panel_style = StyleBoxFlat.new()
	panel_style.bg_color = Color(0.025, 0.055, 0.12, 0.98)
	panel_style.border_color = Color(0.19, 0.87, 1.0)
	panel_style.set_border_width_all(3)
	panel_style.set_corner_radius_all(18)
	panel.add_theme_stylebox_override("panel", panel_style)

	instructions_overlay.add_child(panel)

	# Ruang dalam panel
	var margin = MarginContainer.new()
	margin.add_theme_constant_override("margin_left", 28)
	margin.add_theme_constant_override("margin_right", 28)
	margin.add_theme_constant_override("margin_top", 22)
	margin.add_theme_constant_override("margin_bottom", 18)
	panel.add_child(margin)

	var content = VBoxContainer.new()
	content.add_theme_constant_override("separation", 14)
	margin.add_child(content)

	# Judul
	var heading = Label.new()
	heading.text = "HOW TO PLAY"
	heading.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	heading.add_theme_font_size_override("font_size", 34)
	heading.add_theme_color_override(
		"font_color", Color(0.19, 0.87, 1.0)
	)
	content.add_child(heading)

	var subtitle = Label.new()
	subtitle.text = "Get ready for the ultimate robot battle!"
	subtitle.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	subtitle.add_theme_font_size_override("font_size", 16)
	subtitle.add_theme_color_override("font_color", Color.WHITE)
	content.add_child(subtitle)

	# Kartu kontrol kedua pemain
	var player_cards = HBoxContainer.new()
	player_cards.add_theme_constant_override("separation", 18)
	player_cards.size_flags_vertical = Control.SIZE_EXPAND_FILL
	content.add_child(player_cards)

	add_player_card(
		player_cards,
		"PLAYER 1",
		"W  A  S  D",
		"MOVE",
		"F",
		"SHOOT",
		Color(0.19, 0.87, 1.0)
	)

	add_player_card(
		player_cards,
		"PLAYER 2",
		"↑  ↓  ←  →",
		"MOVE",
		"ENTER",
		"SHOOT",
		Color(1.0, 0.31, 0.64)
	)

	# Informasi orb
	var orb_info = Label.new()
	orb_info.text = "HEALTH ORB: Restore HP     |     SHIELD ORB: Activate protection"
	orb_info.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	orb_info.add_theme_font_size_override("font_size", 13)
	orb_info.add_theme_color_override(
		"font_color", Color(0.75, 0.85, 1.0)
	)
	content.add_child(orb_info)

	# Petunjuk mulai
	var prompt = Label.new()
	prompt.text = (
        "PRESS ANY KEY TO START"
		if start_game
		else "PRESS ANY KEY TO RETURN"
	)
	prompt.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	prompt.add_theme_font_size_override("font_size", 19)
	prompt.add_theme_color_override(
		"font_color", Color(1.0, 0.31, 0.64)
	)
	content.add_child(prompt)

	# Animasi tulisan berkedip
	var blink = create_tween()
	blink.set_loops()
	blink.tween_property(prompt, "modulate:a", 0.25, 0.65)
	blink.tween_property(prompt, "modulate:a", 1.0, 0.65)


func add_player_card(
	parent: HBoxContainer,
	player_title: String,
	movement: String,
	movement_label: String,
	shooting: String,
	shooting_label: String,
	accent: Color
):
	var card = PanelContainer.new()
	card.size_flags_horizontal = Control.SIZE_EXPAND_FILL
	card.size_flags_vertical = Control.SIZE_EXPAND_FILL
	card.custom_minimum_size = Vector2(0, 155)

	var card_style = StyleBoxFlat.new()
	card_style.bg_color = Color(0.04, 0.09, 0.18, 1.0)
	card_style.border_color = accent
	card_style.set_border_width_all(2)
	card_style.set_corner_radius_all(12)
	card.add_theme_stylebox_override("panel", card_style)
	parent.add_child(card)

	var layout = VBoxContainer.new()
	layout.alignment = BoxContainer.ALIGNMENT_CENTER
	layout.add_theme_constant_override("separation", 9)
	card.add_child(layout)

	var name_label = Label.new()
	name_label.text = player_title
	name_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	name_label.add_theme_font_size_override("font_size", 23)
	name_label.add_theme_color_override("font_color", accent)
	layout.add_child(name_label)

	var move_label = Label.new()
	move_label.text = movement
	move_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	move_label.add_theme_font_size_override("font_size", 25)
	move_label.add_theme_color_override("font_color", Color.WHITE)
	layout.add_child(move_label)

	var move_desc = Label.new()
	move_desc.text = movement_label
	move_desc.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	move_desc.add_theme_font_size_override("font_size", 13)
	move_desc.add_theme_color_override("font_color", accent)
	layout.add_child(move_desc)

	var shoot_label = Label.new()
	shoot_label.text = shooting
	shoot_label.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	shoot_label.add_theme_font_size_override("font_size", 23)
	shoot_label.add_theme_color_override("font_color", Color.WHITE)
	layout.add_child(shoot_label)

	var shoot_desc = Label.new()
	shoot_desc.text = shooting_label
	shoot_desc.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	shoot_desc.add_theme_font_size_override("font_size", 13)
	shoot_desc.add_theme_color_override("font_color", accent)
	layout.add_child(shoot_desc)


func _input(event: InputEvent):
	if not instructions_visible:
		return

	var pressed := false

	if event is InputEventKey:
		pressed = event.pressed and not event.echo
	elif event is InputEventMouseButton:
		pressed = event.pressed
	elif event is InputEventJoypadButton:
		pressed = event.pressed

	if pressed:
		close_instructions()


func close_instructions():
	instructions_visible = false

	if is_instance_valid(instructions_overlay):
		instructions_overlay.queue_free()

	if start_after_instructions:
		get_tree().change_scene_to_file("res://scenes/game.tscn")


func _on_exit_button_pressed():
	get_tree().quit()
