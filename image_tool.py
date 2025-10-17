import cv2
import numpy as np
from tkinter import *
from tkinter import filedialog, messagebox
from PIL import Image, ImageTk

# --- Main Application ---
class ImageEditor:
    def __init__(self, root):
        self.root = root
        self.root.title("??? Simple Image Processing Tool")
        self.root.geometry("900x600")
        self.root.configure(bg="#f0f0f0")

        self.image = None
        self.processed_image = None

        # Buttons
        Button(root, text="Load Image", command=self.load_image, width=20).pack(pady=10)
        Button(root, text="Display Image", command=self.display_image, width=20).pack(pady=5)
        Button(root, text="Grayscale", command=self.to_grayscale, width=20).pack(pady=5)
        Button(root, text="Blur", command=self.blur_image, width=20).pack(pady=5)
        Button(root, text="Sharpen", command=self.sharpen_image, width=20).pack(pady=5)
        Button(root, text="Adjust Brightness/Contrast", command=self.adjust_bc, width=20).pack(pady=5)
        Button(root, text="Crop/Resize", command=self.crop_resize, width=20).pack(pady=5)
        Button(root, text="Save Image", command=self.save_image, width=20).pack(pady=5)

        self.panel = Label(root)
        self.panel.pack(pady=10)

    # --- Load Image ---
    def load_image(self):
        file_path = filedialog.askopenfilename(title="Select Image",
                                               filetypes=[("Image Files", "*.jpg *.png *.jpeg *.bmp")])
        if file_path:
            self.image = cv2.imread(file_path)
            self.processed_image = self.image.copy()
            messagebox.showinfo("Success", "? Image loaded successfully!")

    # --- Display Image ---
    def display_image(self):
        if self.processed_image is None:
            messagebox.showwarning("Warning", "No image loaded!")
            return

        img_rgb = cv2.cvtColor(self.processed_image, cv2.COLOR_BGR2RGB)
        img = Image.fromarray(img_rgb)
        img = img.resize((500, 400))
        img_tk = ImageTk.PhotoImage(img)

        self.panel.configure(image=img_tk)
        self.panel.image = img_tk

    # --- Grayscale Filter ---
    def to_grayscale(self):
        if self.image is None:
            messagebox.showwarning("Warning", "Load an image first!")
            return
        self.processed_image = cv2.cvtColor(self.image, cv2.COLOR_BGR2GRAY)
        self.processed_image = cv2.cvtColor(self.processed_image, cv2.COLOR_GRAY2BGR)
        self.display_image()

    # --- Blur Filter ---
    def blur_image(self):
        if self.image is None:
            messagebox.showwarning("Warning", "Load an image first!")
            return
        self.processed_image = cv2.GaussianBlur(self.image, (9, 9), 0)
        self.display_image()

    # --- Sharpen Filter ---
    def sharpen_image(self):
        if self.image is None:
            messagebox.showwarning("Warning", "Load an image first!")
            return
        kernel = np.array([[0, -1, 0],
                           [-1, 5, -1],
                           [0, -1, 0]])
        self.processed_image = cv2.filter2D(self.image, -1, kernel)
        self.display_image()

    # --- Brightness & Contrast Adjustment ---
    def adjust_bc(self):
        if self.image is None:
            messagebox.showwarning("Warning", "Load an image first!")
            return
        alpha = 1.3  # contrast control (1.0-3.0)
        beta = 30    # brightness control (0-100)
        self.processed_image = cv2.convertScaleAbs(self.image, alpha=alpha, beta=beta)
        self.display_image()

    # --- Crop & Resize ---
    def crop_resize(self):
        if self.image is None:
            messagebox.showwarning("Warning", "Load an image first!")
            return

        h, w = self.image.shape[:2]
        cropped = self.image[50:h-50, 50:w-50]  # crop edges
        self.processed_image = cv2.resize(cropped, (400, 400))
        self.display_image()

    # --- Save Processed Image ---
    def save_image(self):
        if self.processed_image is None:
            messagebox.showwarning("Warning", "No image to save!")
            return

        file_path = filedialog.asksaveasfilename(defaultextension=".jpg",
                                                 filetypes=[("JPEG", "*.jpg"), ("PNG", "*.png")])
        if file_path:
            cv2.imwrite(file_path, self.processed_image)
            messagebox.showinfo("Saved", f"?? Image saved as {file_path}")

# --- Run App ---
if __name__ == "__main__":
    root = Tk()
    app = ImageEditor(root)
    root.mainloop()
