"""
Project: Phone Number and Email Address Extractor using regex

Idea:
    This only takes the idea/project given by the text.
    The code is custom

Flow:
    Program can run with CLI args
        - option to pass a text type file to have data extracted 
    Program can run with no CLI args
        - file paths can then be entered to have data extracted
"""

import argparse
import os
import re

class Extractor:
    email_pattern = r"\S+\@\S+\.\S+"
    phone_pattern = r"(?<!\d)(?:\+?\d{1,3}[ .-])?\(?\d{3}\)?[ .-]?\d{3}[ .-]?\d{4}(?!\d)"

    @classmethod    
    def extract_from_file(cls, file_path: str, emails: bool = False, phones: bool = False) -> str:
        with open(file_path) as f:
            text = f.read()

        found_emails = []
        if emails:
            found_emails = cls.extract_email(text)

        found_phones = []
        if phones:
            found_phones = cls.extract_phone(text)
        
        return found_emails, found_phones

    @classmethod
    def extract_phone(cls, text: str) -> str | list:
        return re.findall(cls.phone_pattern, text)

    @classmethod
    def extract_email(cls, text: str) -> str | list:
        return re.findall(cls.email_pattern, text)

class Parser:
    @classmethod
    def _parser(cls, argv=None):
        parser = argparse.ArgumentParser(description="Phone and Email extractor")
        parser.add_argument("-i", "--input", type=Parser.file_exists, help="Path to input file")
        parser.add_argument("-e", "--email", action="store_true")
        parser.add_argument("-p", "--phone", action="store_true")
        return parser.parse_args(argv)

    def file_exists(file_path):
        if os.path.exists(file_path):
            return file_path
        else:
            raise argparse.ArgumentTypeError(f"File Not Found: {file_path}")

class Controller:
    def __init__(self, args):
        self.args = args

        if self.args.input is None:
            self.get_new_input()
        if not self.args.email  and not self.args.phone:
            self.get_new_options()
        
        self.run()

    def get_new_input(self):
        while True:
            file_path = input("Enter the file path to be extracted: ").strip()
            if not file_path:
                raise SystemExit
            if os.path.exists(file_path):
                self.args.input = file_path
                return
            print(f"File not found : {file_path}")
            
    def get_new_options(self):
        choice = ""
        while choice not in ("e", "p", "b"):
            choice = input("Would you like to extract (e)mails, (p)hones, or (b)oth: ").strip().lower()

        self.args.email = choice in ("e", "b")
        self.args.phone = choice in ("p", "b")

    def run(self):
        emails, phones = Extractor.extract_from_file(self.args.input, self.args.email, self.args.phone)
        for e in emails:
            print(e)
        for p in phones:
            print(p)

if __name__ == "__main__":
    Controller(Parser._parser())