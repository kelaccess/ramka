from flask import Flask, jsonify, send_from_directory
import os

app = Flask(__name__)

imgs = []

def increment_pointer():
    with open(os.path.join(os.path.dirname(__file__), "pointer")) as p:
        new = str(int(p.read()) + 1)
    with open(os.path.join(os.path.dirname(__file__), "pointer")) as p:
        p.write(new)

def get_pointer():
    with open(os.path.join(os.path.dirname(__file__), "pointer")) as p:
        return p.read().strip().split(' ')[0]

def update_imgs():
    pass

@app.route("/p")
def index():
    to_return = "-1"
    if imgs:
        to_return = ""
        for i in range(len(imgs)):
            to_return = to_return + " " + str(imgs[i]) + ".jpg"
    return to_return

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=20498)
