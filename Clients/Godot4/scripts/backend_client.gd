extends Node
class_name BackendClient

## Lightweight HTTP client connecting Godot 4 to the Fourth Calamity NestJS backend.

signal api_response(endpoint: String, ok: bool, data: Variant)

@export var base_url: String = "http://127.0.0.1:3000/api"

var session_token: String = ""
var account_id: String = ""
var character_id: String = ""

func dev_login(provider_id: String = "godot-lowspec-user") -> void:
	_send_json("POST", "/auth/dev-login", {"providerId": provider_id})

func create_character(char_name: String = "AshlandsNomad", region_id: String = "ashlands") -> void:
	if account_id.is_empty():
		return
	_send_json("POST", "/characters", {
		"accountId": account_id,
		"characterName": char_name,
		"regionId": region_id,
	})

func save_character_state(pos: Vector3, survival: SurvivalSystem) -> void:
	if character_id.is_empty():
		return
	_send_json("PATCH", "/characters/%s/state" % character_id, {
		"regionId": "ashlands",
		"positionX": pos.x,
		"positionY": pos.y,
		"positionZ": pos.z,
		"health": survival.health,
		"stamina": survival.stamina,
		"hunger": survival.hunger,
		"hydration": survival.hydration,
		"radiation": survival.radiation,
	})

func record_discovery(discovery_id: String) -> void:
	if character_id.is_empty():
		return
	_send_json("POST", "/research/discover", {
		"characterId": character_id,
		"discoveryId": discovery_id,
	})

func send_presence(pos: Vector3, faction_id: String = "vanguard", region_id: String = "ashlands", shard_id: String = "ashlands-local", display_name: String = "GodotNomad") -> void:
	if character_id.is_empty():
		return
	_send_json("POST", "/shards/%s/presence" % shard_id, {
		"characterId": character_id,
		"displayName": display_name,
		"regionId": region_id,
		"factionId": faction_id,
		"x": pos.x,
		"y": pos.y,
		"z": pos.z,
	})

func fetch_presence(shard_id: String = "ashlands-local", region_id: String = "ashlands") -> void:
	_send_json("GET", "/shards/%s/presence?regionId=%s" % [shard_id, region_id], {})

func _send_json(method: String, path: String, payload: Dictionary) -> void:
	var req := HTTPRequest.new()
	add_child(req)
	req.request_completed.connect(func(_res: int, code: int, _hdrs: PackedStringArray, body: PackedByteArray) -> void:
		var ok := code >= 200 and code < 300
		var parsed: Variant = JSON.parse_string(body.get_string_from_utf8())
		if ok and path == "/auth/dev-login" and parsed is Dictionary:
			session_token = str(parsed.get("sessionToken", ""))
			var acc: Dictionary = parsed.get("account", {})
			account_id = str(acc.get("id", ""))
		elif ok and path == "/characters" and parsed is Dictionary:
			character_id = str(parsed.get("id", ""))
		api_response.emit(path, ok, parsed)
		req.queue_free()
	)
	var http_method := HTTPClient.METHOD_GET if method == "GET" else (HTTPClient.METHOD_POST if method == "POST" else HTTPClient.METHOD_PATCH)
	var headers := PackedStringArray(["Content-Type: application/json"])
	if not session_token.is_empty():
		headers.append("Authorization: Bearer " + session_token)
	var body_str := "" if method == "GET" else JSON.stringify(payload)
	req.request(base_url + path, headers, http_method, body_str)
