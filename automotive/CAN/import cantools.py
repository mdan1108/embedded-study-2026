import cantools

db = cantools.database.load_file("demo.dbc")
print(db.decode_message(0x100, bytes([0xD0, 0x07, 0x5A, 0, 0, 0, 0, 0])))
print(db.encode_message(0x100, {"EngineSpeed": 500, "CoolantTemp": 50}).hex(" "))