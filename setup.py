from cx_Freeze import setup, Executable

setup(name="Directory tree", executables=[Executable("Directory tree script.py")], options={"build_exe": {"excludes": ["tkinter"]}})
