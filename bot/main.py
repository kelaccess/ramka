from flask import Flask, jsonify, send_from_directory
import os

app = Flask(__name__)

imgs = []

def update_imgs():
    images_dir = os.path.join(os.path.dirname(__file__), "images")
    imgs[:] = [
        f for f in os.listdir(images_dir)
        if os.path.isfile(os.path.join(images_dir, f))
        and f.lower().endswith((".jpg", ".jpeg"))
    ]

@app.route("/p")
def index():
    update_imgs()
    return " ".join(imgs)

@app.route("/files/<filename>")
def get_photo(filename:str):
    if filename:
        return send_from_directory(os.path.join(os.path.dirname(__file__), "images"), filename)
    else:
        return "not found"

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=20498)
