import os
import sys
import pickle
import logging
import hashlib
import datetime
import numpy as np
from PIL import Image
import streamlit as st
import face_recognition
import main_util as util

st.set_page_config(page_title="FaceAuth", layout="centered", initial_sidebar_state="collapsed")

with open("styles.css") as f:
    st.markdown(f"<style>{f.read()}</style>", unsafe_allow_html=True)

db_dir = "./db"
log_path = "./log.txt"

# Configure Industry Standard Application Logging
logger = logging.getLogger("FaceAuth")
logger.setLevel(logging.INFO)
if not logger.handlers:
    formatter = logging.Formatter(
        "%(asctime)s | %(levelname)-8s | %(name)s | %(message)s",
        datefmt="%Y-%m-%d %H:%M:%S",
    )

    file_handler = logging.FileHandler(log_path, mode="a")
    file_handler.setFormatter(formatter)
    logger.addHandler(file_handler)

    stream_handler = logging.StreamHandler(sys.stdout)
    stream_handler.setFormatter(formatter)
    logger.addHandler(stream_handler)

if not os.path.exists(db_dir):
    os.makedirs(db_dir)


def get_latest_status(user_name):
    try:
        with open(log_path, "r") as f:
            lines = f.readlines()
            for line in reversed(lines):
                if f"'{user_name}'" in line or f"{user_name}," in line:
                    if "check-in" in line or ",in\n" in line:
                        return "in"
                    elif "check-out" in line or ",out\n" in line:
                        return "out"
    except FileNotFoundError:
        pass
    return None


st.markdown("<h1 class='main-title'>FaceAuth</h1>", unsafe_allow_html=True)
st.markdown("<p class='sub-title'></p>", unsafe_allow_html=True)

tab1, tab2, tab3 = st.tabs(["Check In", "Check Out", "Register User"])

with tab1:
    st.markdown("<h3 style='text-align:center;'>Welcome back!</h3>", unsafe_allow_html=True)
    st.markdown(
        "<p style='text-align:center; color:#8A92A6; margin-bottom:1rem;'>Look at the camera and snap a photo to clock in for the day.</p>",
        unsafe_allow_html=True,
    )

    enable_login = st.toggle("Enable Camera", key="toggle_login")

    if enable_login:
        img_file = st.camera_input("Ready? Say cheese!", label_visibility="collapsed", key="login_cam")
        if img_file is not None:
            img_hash = hashlib.md5(img_file.getvalue()).hexdigest()
            if st.session_state.get("last_processed_login") != img_hash:
                st.session_state["last_processed_login"] = img_hash

                image = Image.open(img_file)
                img_array = np.array(image)

                name = util.recognize(img_array, db_dir)
                if name in ["unknown_person", "no_persons_found"]:
                    logger.warning("Failed check-in attempt: Face not recognized.")
                    st.error("Hmm, I didn't catch a face or recognize you! Have you registered yet?")
                else:
                    status = get_latest_status(name)
                    if status == "in":
                        logger.warning(f"Prevented double check-in for '{name}'.")
                        st.warning(f"You're already checked in, {name}!")
                    else:
                        logger.info(f"Successful check-in: User '{name}'")
                        st.success(f"Welcome back, {name}! You're all checked in.")

with tab2:
    st.markdown("<h3 style='text-align:center;'>Heading out?</h3>", unsafe_allow_html=True)
    st.markdown(
        "<p style='text-align:center; color:#8A92A6; margin-bottom:1rem;'>Snap a quick photo so we can safely clock you out.</p>",
        unsafe_allow_html=True,
    )

    enable_logout = st.toggle("Enable Camera", key="toggle_logout")

    if enable_logout:
        img_file = st.camera_input("Say Cheese!", label_visibility="collapsed", key="logout_cam")
        if img_file is not None:
            img_hash = hashlib.md5(img_file.getvalue()).hexdigest()
            if st.session_state.get("last_processed_logout") != img_hash:
                st.session_state["last_processed_logout"] = img_hash

                image = Image.open(img_file)
                img_array = np.array(image)

                name = util.recognize(img_array, db_dir)
                if name in ["unknown_person", "no_persons_found"]:
                    logger.warning("Failed check-out attempt: Face not recognized.")
                    st.error("Hmm, I didn't recognize that face. Let's try again!")
                else:
                    status = get_latest_status(name)
                    if status == "out":
                        logger.warning(f"Prevented double check-out for '{name}'.")
                        st.warning(f"You're already checked out, {name}!")
                    elif status is None:
                        logger.warning(f"Prevented check-out before check-in for '{name}'.")
                        st.warning(f"You haven't checked in yet, {name}!")
                    else:
                        logger.info(f"Successful check-out: User '{name}'")
                        st.success(f"You're checked out, {name}. Have an awesome rest of your day!")

with tab3:
    st.markdown("<h3 style='text-align:center;'>Join the Team</h3>", unsafe_allow_html=True)
    st.markdown(
        "<p style='text-align:center; color:#8A92A6; margin-bottom:1rem;'>Enter your name and take a clear portrait to secure your account.</p>",
        unsafe_allow_html=True,
    )

    username = st.text_input("What should we call you? (Enter your name)")

    enable_register = st.toggle("Enable Camera", key="toggle_register")
    img_file = None
    if enable_register:
        img_file = st.camera_input("Time for your headshot!", label_visibility="collapsed", key="reg_cam")

    register_clicked = st.button("Register User", type="primary")

    if register_clicked:
        if not username.strip():
            logger.warning("Registration blocked: Username empty.")
            st.warning("Oops! Don't forget to tell us your name.")
        elif img_file is None:
            logger.warning("Registration blocked: Image file missing.")
            st.warning("We still need a picture of you!")
        else:
            image = Image.open(img_file)
            img_array = np.array(image)

            embeddings = face_recognition.face_encodings(img_array)
            if len(embeddings) > 0:
                with open(os.path.join(db_dir, f"{username.strip()}.pickle"), "wb") as file:
                    pickle.dump(embeddings[0], file)
                logger.info(f"Successful registration: User '{username.strip()}' created.")
                st.success(f"Awesome! You're all set, {username}. You can now check in anytime.")
                st.balloons()
            else:
                logger.error("Failed registration: No face detected in captured image.")
                st.error("I couldn't quite see a face in that photo. Could you try one more time?")
