import streamlit as st
import subprocess 
import os

# --- Setup Paths ---
current_folder = os.path.dirname(os.path.abspath(__file__))
exe_path = os.path.join(current_folder, "DNA_App.exe")
report_path = os.path.join(current_folder, "match_report.txt")
temp_input_path = os.path.join(current_folder, "temp_uploaded.fasta")

# --- Web Page UI ---
st.title("🧬 DNA Sequence Matcher Web App")
st.write("Upload a `.fasta` or `.txt` file to find genetic mutations!")

# 1. The Web File Uploader
uploaded_file = st.file_uploader("Choose a DNA file", type=["fasta", "txt"])

if uploaded_file is not None:
    # 2. Websites handle files differently. We have to save the uploaded file 
    # temporarily so your C++ engine can find it on the hard drive.
    with open(temp_input_path, "wb") as f:
        f.write(uploaded_file.getbuffer())
    
    st.success(f"Successfully uploaded: {uploaded_file.name}")

    # 3. The Run Button
    if st.button("Run C++ Engine", type="primary"):
        with st.spinner("Calculating alignments..."): # Shows a cool loading spinner!
            try:
                # Feed the temporary web file into the C++ program
                inputs = f"F\ntemp_uploaded.fasta\nN\n" 
                subprocess.run([exe_path], input=inputs, text=True, capture_output=True, cwd=current_folder)
                
                # Read the report and show it on the webpage
                if os.path.exists(report_path):
                    with open(report_path, "r") as file:
                        report_data = file.read()
                    
                    st.subheader("Match Report:")
                    st.code(report_data, language="text") # Displays it in a neat block
                else:
                    st.error("Error: match_report.txt not found!")
                    
            except Exception as e:
                st.error(f"Failed to run C++ program: {e}")