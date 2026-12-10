from pathlib import Path

base=Path(__file__).parent

def read_file(path):
    with open(path,"r",encoding="utf-8")as f:
        return f.read()
def write_file(path,text):
     with open(path,"w",encoding="utf-8")as f:
          f.write(text)

if __name__=="__main__":
        write_file(base/"t.txt","hello\n")
        print(read_file(base/"t.txt"))
        try:
             print(read_file(base/"no.txt"))
        except FileNotFoundError:
             print("文件不存在")
     