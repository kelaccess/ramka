from pydoc import text

from PIL import Image, ImageOps
import os
from telegram import Update
from telegram.ext import Application, ApplicationBuilder, MessageHandler, CommandHandler, CallbackQueryHandler, filters, ContextTypes
from random import randint

size = (320, 240)

def generate_key():
    with open(os.path.join(os.path.dirname(__file__), "data"), "a") as f:
        key = randint(10000, 99999)
        if is_in_data(key):
            generate_key()
            f.close()
            return False
        f.write(f"{key}\n")
        f.close()
        return key

def is_in_data(key):
    with open(os.path.join(os.path.dirname(__file__), "data"), "r") as f:
        return key in f.read().split()

def convert(filename):
    im = Image.open(os.path.join(os.path.dirname(__file__), filename))
    im = im.convert("RGB")
    im = ImageOps.fit(im, size)

    im.save(os.path.join(os.path.dirname(__file__), f"images/{generate_key()}.jpg"))

def rotate():
    with open(os.path.join(os.path.dirname(__file__), "data"), "r") as f:
        lines = f.readlines()

    if len(lines) > 10:
        top = lines[0].strip()
        image_path = os.path.join(os.path.dirname(__file__), f"images/{top}.jpg")

        if os.path.exists(image_path):
            os.remove(image_path)

        with open(os.path.join(os.path.dirname(__file__), "data"), "w") as f:
            f.writelines(lines[1:])

def clear_images():
    images_dir = os.path.join(os.path.dirname(__file__), "images")

    if not os.path.exists(images_dir):
        return

    for entry in os.listdir(images_dir):
        entry_path = os.path.join(images_dir, entry)
        if os.path.isfile(entry_path):
            os.remove(entry_path)

async def handle_photo(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not update.message: return
    file = await update.message.photo[-1].get_file()
    await file.download_to_drive("raw_temp.jpg")
    convert("raw_temp.jpg")
    os.remove(os.path.join(os.path.dirname(__file__), "raw_temp.jpg"))
    rotate()
    await update.message.reply_text("saved")

async def handle_text(update: Update, context: ContextTypes.DEFAULT_TYPE):
    if not update.message: return
    msg = update.message.text
    if msg == "rm":
        open(os.path.join(os.path.dirname(__file__), "data"), "w")
        clear_images()
        await update.message.reply_text("done")
    else:
        await update.message.reply_text("?")

def get_token():
    with open(os.path.join(os.path.dirname(__file__), "token"), "r") as f:
        return str(f.read().strip())

if __name__ == "__main__":
    app = ApplicationBuilder().token(get_token()).build()
    app.add_handler(MessageHandler(filters.PHOTO, handle_photo))
    app.add_handler(MessageHandler(filters.TEXT, handle_text))
    app.run_polling()
