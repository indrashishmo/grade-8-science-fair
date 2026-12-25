@echo off

call .env\Scripts\activate.bat

python src\helloworld.py

echo Checking OpenCV...


python -m pip install -r requirements.txt

python draft/hazard_detector.py
pause