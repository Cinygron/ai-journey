text="A man, a plan, a canal: Panama"
def is_palindrome(text):
    cleaned_text = ''.join(c.lower() for c in text if c.isalnum())
    return cleaned_text == cleaned_text[::-1]
print(is_palindrome(text))    # True