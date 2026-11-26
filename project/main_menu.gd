
extends Control

@onready var menu_animation: AnimationPlayer = $MenuAnimation
@onready var player1_robot: Label = $Player1Robot
@onready var player2_robot: Label = $Player2Robot


func _ready():
	menu_animation.play("NeonPulse")

	floating_animation(player1_robot, 270.0, 0.0)
	floating_animation(player2_robot, 270.0, 1.0)


func floating_animation(robot: Label, base_y: float, delay: float):
	await get_tree().create_timer(delay).timeout

	var tween = create_tween()
	tween.set_loops()

	tween.tween_property(
		robot,
		"position:y",
		base_y - 20.0,
		1.2
	).set_trans(Tween.TRANS_SINE).set_ease(Tween.EASE_IN_OUT)

	tween.tween_property(
		robot,
		"position:y",
		base_y,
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
