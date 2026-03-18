import streamlit as st
import subprocess 
import os
import platform

# --- Setup Paths ---
current_folder = os.path.dirname(os.path.abspath(__file__))
report_path = os.path.join(current_folder, "match_report.txt")
temp_input_path = os.path.join(current_folder, "temp_uploaded.fasta")

# 1. Server Magic: Check if we are on Windows or Linux
is_windows = platform.system() == "Windows"
exe_name = "DNA_App.exe" if is_windows else "DNA_App"
exe_path = os.path.join(current_folder, exe_name)

# 2. Automatically compile C++ if the engine is missing (like on a new cloud server)
if not os.path.exists(exe_path):
    st.info("⚙️ Cloud Server detected: Compiling C++ Engine...")
    subprocess.run(["g++", "main.cpp", "matcher.cpp", "-o", exe_name], cwd=current_folder)

# --- Web Page UI ---
st.title("🧬 DNA Sequence Matcher Web App")
st.write("Upload a `.fasta` or `.txt` file to find genetic mutations!")

uploaded_file = st.file_uploader("Choose a DNA file", type=["fasta", "txt"])

if uploaded_file is not None:
    with open(temp_input_path, "wb") as f:
        f.write(uploaded_file.getbuffer())
    
    st.success(f"Successfully uploaded: {uploaded_file.name}")

    if st.button("Run C++ Engine", type="primary"):
        with st.spinner("Calculating alignments..."): 
            try:
                # Linux needs './' to run programs, Windows doesn't.
                run_command = [exe_path] if is_windows else [f"./{exe_name}"]
                
                inputs = f"F\ntemp_uploaded.fasta\nN\n" 
                subprocess.run(run_command, input=inputs, text=True, capture_output=True, cwd=current_folder)
                
                if os.path.exists(report_path):
                    with open(report_path, "r") as file:
                        report_data = file.read()
                    st.subheader("Match Report:")
                    st.code(report_data, language="text")
                else:
                    st.error("Error: match_report.txt not found!")
                    
            except Exception as e:
                st.error(f"Failed to run C++ program: {e}")
