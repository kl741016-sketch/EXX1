import os
import sys

def binary_file_to_hex_with_colon_and_spaces(input_file_path, output_file_path, chunk_size=16):
    try:
        with open(input_file_path, 'rb') as binary_file, open(output_file_path, 'w') as output_file:
            line_number = 0
            while True:
                binary_chunk = binary_file.read(chunk_size)
                if not binary_chunk:
                    break
                hex_chunk = binary_chunk.hex()
                spaced_hex_chunk = ' '.join([hex_chunk[i:i+2] for i in range(0, len(hex_chunk), 2)])
                output_file.write(f'{line_number:08x}: {spaced_hex_chunk}\n')
                line_number += 1

        print(f"Hex representation saved to {output_file_path}")
    except FileNotFoundError:
        print(f"File not found: {input_file_path}")

def process_directory(input_directory, output_directory):
    if not os.path.exists(output_directory):
        os.makedirs(output_directory)
    
    for filename in os.listdir(input_directory):
        input_file_path = os.path.join(input_directory, filename)
        output_file_path = os.path.join(output_directory, f"{filename}")
        if os.path.isfile(input_file_path):
            binary_file_to_hex_with_colon_and_spaces(input_file_path, output_file_path)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: python script_name.py <input_directory> <output_directory>")
        sys.exit(1)
    
    input_directory  = sys.argv[1]
    output_directory = sys.argv[2]
    
    process_directory(input_directory, output_directory)
