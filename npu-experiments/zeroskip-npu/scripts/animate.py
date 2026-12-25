from PIL import Image, ImageDraw, ImageFont
lines = open("docs/trace.txt").read().split("\n")
v = list(map(int, lines[0].split()))
A = [v[i*4:i*4+4] for i in range(4)]; B = [v[16+i*4:16+i*4+4] for i in range(4)]
rows = [list(map(int, l.split())) for l in lines[1:] if l]
font = ImageFont.load_default(size=18); small = ImageFont.load_default(size=14)
frames, done, skipped = [], 0, 0
for t, mac, skip, *acc in rows:
    im = Image.new("RGB", (640, 640), "#0f172a"); d = ImageDraw.Draw(im)
    done += bin(mac).count("1"); skipped += bin(skip).count("1")
    d.text((20, 16), f"Zero-skip systolic array   cycle {t+1}/10", font=font, fill="white")
    d.text((20, 44), f"multiplications done: {done}   skipped: {skipped}", font=font, fill="#fbbf24")
    for i in range(4):
        for j in range(4):
            x, y, n = 120 + j*120, 130 + i*120, 4*i+j
            col = "#16a34a" if mac >> n & 1 else "#64748b" if skip >> n & 1 else "#1e293b"
            d.rounded_rectangle((x, y, x+100, y+100), 12, fill=col, outline="#94a3b8", width=2)
            k = t - i - j
            if 0 <= k <= 3:
                d.text((x+50, y+28), f"{A[i][k]} x {B[k][j]}", font=small, fill="white", anchor="mm")
            d.text((x+50, y+68), str(acc[n]), font=font, fill="white", anchor="mm")
    for i in range(4):
        d.text((60, 180+i*120), f"A{i} >", font=font, fill="#93c5fd", anchor="mm")
        d.text((170+i*120, 105), f"B{i} v", font=font, fill="#f9a8d4", anchor="mm")
    d.text((20, 614), "green = computing    grey = skipped (a zero)    number = running sum", font=small, fill="#cbd5e1")
    frames.append(im)
frames[0].save("docs/demo.gif", save_all=True, append_images=frames[1:], duration=[900]*9+[3000], loop=0)
frames[4].save("docs/frame.png")
