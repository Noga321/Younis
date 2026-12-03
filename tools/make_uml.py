import sys
from reportlab.lib.pagesizes import A4, landscape
from reportlab.pdfgen import canvas
from reportlab.lib import colors

OUT = sys.argv[1]
W, H = landscape(A4)
c = canvas.Canvas(OUT, pagesize=(W, H))
c.setTitle("HomeTaste Egypt - UML Class Diagram")
FS, LH = 6.9, 8.2          # font size, line height
HEAD = colors.HexColor("#1F4E79"); FILL = colors.HexColor("#F3F7FB")

boxes = {}
def box(key, x, top, w, title, attrs, methods, stereo=None):
    head_lines = 2 if stereo else 1
    h = (head_lines * LH + 5) + (len(attrs) * LH + 5) + (len(methods) * LH + 5)
    y = top - h
    c.setStrokeColor(HEAD); c.setLineWidth(0.9)
    c.setFillColor(FILL); c.rect(x, y, w, h, fill=1, stroke=1)
    hh = head_lines * LH + 5
    c.setFillColor(HEAD); c.rect(x, top - hh, w, hh, fill=1, stroke=1)
    c.setFillColor(colors.white)
    ty = top - LH + 1
    if stereo:
        c.setFont("Helvetica-Oblique", FS - 0.5); c.drawCentredString(x + w / 2, ty, stereo); ty -= LH
    c.setFont("Helvetica-BoldOblique" if key == "User" else "Helvetica-Bold", FS + 1)
    c.drawCentredString(x + w / 2, ty - 0.5, title)
    c.setFillColor(colors.black)
    yy = top - hh
    c.setStrokeColor(HEAD); c.line(x, yy - len(attrs) * LH - 5, x + w, yy - len(attrs) * LH - 5)
    ty = yy - LH + 0.5
    for a in attrs:
        c.setFont("Helvetica-Oblique" if "{static}" in a else "Helvetica", FS); c.drawString(x + 3, ty, a); ty -= LH
    ty -= 5
    for m in methods:
        c.setFont("Helvetica-Oblique" if (m.endswith("= 0") or "{static}" in m) else "Helvetica", FS); c.drawString(x + 3, ty, m); ty -= LH
    boxes[key] = (x, y, w, h)
    return y

def poly_line(pts):
    c.setStrokeColor(colors.black); c.setLineWidth(0.8)
    p = c.beginPath(); p.moveTo(*pts[0])
    for q in pts[1:]: p.lineTo(*q)
    c.drawPath(p, stroke=1, fill=0)

def head(tip, direction, kind):
    """Draw a relationship end marker at tip. direction = unit vector pointing from line INTO the tip."""
    import math
    dx, dy = direction; px, py = -dy, dx
    x, y = tip
    c.setLineWidth(0.8); c.setStrokeColor(colors.black)
    if kind == "tri":
        L, Wd = 9, 5
        pts = [(x, y), (x - dx*L + px*Wd, y - dy*L + py*Wd), (x - dx*L - px*Wd, y - dy*L - py*Wd)]
        c.setFillColor(colors.white)
    else:
        L, Wd = 13, 4.5
        pts = [(x, y), (x - dx*L/2 + px*Wd, y - dy*L/2 + py*Wd), (x - dx*L, y - dy*L), (x - dx*L/2 - px*Wd, y - dy*L/2 - py*Wd)]
        c.setFillColor(colors.black if kind == "filled" else colors.white)
    p = c.beginPath(); p.moveTo(*pts[0])
    for q in pts[1:]: p.lineTo(*q)
    p.close(); c.drawPath(p, stroke=1, fill=1)
    return (x - dx*L, y - dy*L)

def label(x, y, text, align="l"):
    c.setFont("Helvetica-Oblique", FS - 0.4); c.setFillColor(colors.HexColor("#333333"))
    {"l": c.drawString, "r": c.drawRightString, "c": c.drawCentredString}[align](x, y, text)
    c.setFillColor(colors.black)

# ---------- title ----------
c.setFont("Helvetica-Bold", 12); c.setFillColor(HEAD)
c.drawString(20, H - 22, "HomeTaste Egypt - Homemade Food Delivery System: UML Class Diagram")
c.setFont("Helvetica", 7.5); c.setFillColor(colors.black)
c.drawString(20, H - 33, "CS211 / SCS213 - C++ OOP Term Project, Version 4    |    Team: <names and IDs>")

TOP = H - 45
# ---------- left column: inheritance chain ----------
uy = box("User", 20, TOP, 190, "User", [
    "# userId : int", "# name : string", "# area : string", "- totalUsers : int {static}"], [
    "+ User(userId, name, area)", "+ User(const User&)", "+ ~User() {virtual}",
    "+ displayInfo() const = 0", "+ getRole() const : string = 0",
    "+ getUserId() / getName() / getArea()", "+ getTotalUsers() : int {static}"], stereo="<<abstract>>")
cy = box("Customer", 20, uy - 34, 190, "Customer", [
    "- ordersPlaced : int", "- loyaltyPoints : int", "- totalSpentEGP : double"], [
    "+ Customer(userId, name, area)", "+ displayInfo() const {override}", "+ getRole() const : string  (\"Customer\")",
    "+ calculatePoints(amount) : int {virtual}", "     1 point per 10 EGP",
    "+ recordOrder(amount) {virtual}", "+ getAverageSpend() : double", "+ getOrdersPlaced() / getLoyaltyPoints()"])
vy = box("Vip", 20, cy - 34, 190, "VipCustomer", ["- cashbackEGP : double"], [
    "+ VipCustomer(userId, name, area)", "+ VipCustomer(const Customer&, cashback = 0)",
    "     (converting constructor)", "+ displayInfo() const {override}", "+ getRole() const : string  (\"VIP\")",
    "+ calculatePoints(amount) : int {override}", "     2 points per 10 EGP",
    "+ recordOrder(amount) {override}  +2% cashback", "+ getCashbackEGP() : double"])

# ---------- middle: controller, order, details ----------
hy = box("HTS", 262, TOP, 268, "HomeTasteSystem", [
    "- customers : Customer**  [1000]      - campaigns : Campaign**  [50]",
    "- chefs : Chef**  [100]                      - orders : Order**  [5000]",
    "- customerCount, campaignCount, chefCount, orderCount : int",
    "- nextCustomerId, nextCampaignId, nextChefId, nextOrderId : int"], [
    "+ HomeTasteSystem()  /  ~HomeTasteSystem()  /  run()",
    "+ findCustomer(name) : Customer*         + findChef(name) : Chef*",
    "+ findOrder(id) : Order*                       + findCampaign(type) : Campaign*",
    "+ registerCustomer()  + registerChef()  + placeOrder()",
    "+ deliverOrder()  + cancelOrder()  + compareOrders()",
    "+ viewCampaigns()  + viewChefs()  + viewOrders()",
    "+ displayAllCustomers()   - printUser(const User*)"], stereo="<<controller>>")
oy = box("Order", 262, hy - 44, 268, "Order", [
    "- orderId : int", "- customer : Customer*      - chef : Chef*      - campaign : Campaign*",
    "- details : DeliveryDetails", "- foodCategory : FoodCategory      - status : OrderStatus",
    "- orderValueEGP, discountPercent, customerRating : double",
    "- totalOrders : int {static}"], [
    "+ Order(id, customer, chef, campaign, details, category, value, discount)",
    "+ calculateDiscountAmount() : double", "+ calculateFinalValue() : double",
    "+ markDelivered(rating, deliveryTimeMin)        + cancel()",
    "+ operator==(const Order&) : bool        + operator>(const Order&) : bool",
    "+ operator<<(ostream&, const Order&) {friend}",
    "+ getTotalOrders() : int {static}"], stereo="<<event>>")
dy = box("DD", 262, oy - 40, 175, "DeliveryDetails", [
    "- area : string", "- weather : WeatherCondition", "- deliveryTimeMin : double"], [
    "+ DeliveryDetails(area, weather, time = 0)", "+ isValid() : bool",
    "+ operator==(const DeliveryDetails&) : bool", "+ toString() : string"], stereo="<<value>>")

# ---------- right column ----------
RX, RW = 600, 222
ky = box("Campaign", RX, TOP, RW, "Campaign", [
    "- campaignId : int", "- name : string", "- type : CampaignType", "- defaultDiscountPercent : double"], [
    "+ Campaign(id, name, type, discount)", "+ displayCampaign() const"], stereo="<<catalogue>>")
fy = box("Chef", RX, hy - 44, RW, "Chef", [
    "- chefId : int      - name : string", "- specialty : FoodCategory", "- completedOrders : int",
    "- cumulativeRating, totalEarningsEGP : double", "- orderBook : Order**  (owned array, x2 when full)",
    "- orderCount : int      - orderCapacity : int = 2"], [
    "+ Chef(chefId, name, specialty)", "+ Chef(const Chef&)  + operator=(const Chef&)  + ~Chef()",
    "+ addOrder(Order*) : bool    + removeOrder(Order*) : bool",
    "+ operator+=(Order*) : Chef&    + operator-=(Order*) : Chef&",
    "+ recordDelivery(netAmount, rating)", "+ getAverageRating() : double   + displayChef()",
    "+ operator<<(ostream&, const Chef&) {friend}"], stereo="<<container>>")
ey = box("Enums", RX, fy - 22, RW, "Enums.h", [
    "WeatherCondition { CLEAR, HOT, DUSTY }", "FoodCategory { KOSHARI, MAHSHI, SEAFOOD }",
    "CampaignType { NONE, RAMADAN, EID, WEEKEND }", "OrderStatus { PENDING, DELIVERED, CANCELLED }"], [
    "+ xxxToString(Xxx) : string", "+ stringToXxx(const string&) : Xxx  (text or menu no.)"],
    stereo="<<enumeration>> x 4")

def B(k):
    return boxes[k]

ux, uy0, uw, uh = B("User"); cx, cy0, cw, ch = B("Customer"); vx, vy0, vw, vh = B("Vip")
hx, hy0, hw, hh = B("HTS"); ox, oy0, ow, oh = B("Order"); dx_, dy0, dw, dh = B("DD")
kx, ky0, kw, kh = B("Campaign"); fx, fy0, fw, fh = B("Chef")

# ---------- inheritance ----------
poly_line([(cx + cw/2, cy0 + ch), (cx + cw/2, uy0 - 9)]); head((cx + cw/2, uy0), (0, 1), "tri")
poly_line([(vx + vw/2, vy0 + vh), (vx + vw/2, cy0 - 9)]); head((cx + cw/2, cy0), (0, 1), "tri")
label(cx + cw/2 + 6, cy0 + ch + 12, "inheritance"); label(cx + cw/2 + 6, vy0 + vh + 12, "inheritance")

# ---------- composition: Order owns DeliveryDetails ----------
t = head((dx_ + 40, oy0), (0, 1), "filled")
poly_line([(dx_ + 40, dy0 + dh), t]); label(dx_ + 46, dy0 + dh + 6, "details  1  (composition)")

# ---------- aggregation: Order -> Customer, Campaign, Chef ----------
ya = oy0 + oh - 58
t = head((ox, ya), (1, 0), "hollow"); poly_line([t, (cx + cw, ya)])
label(cx + cw + 4, ya + 3, "customer  1"); label(ox - 15, ya - 9, "0..*", "r")

ycamp = ky0 + 14
xv = hx + hw + 22
t = head((ox + ow, oy0 + oh - 14), (-1, 0), "hollow")
poly_line([t, (xv, oy0 + oh - 14), (xv, ycamp), (kx, ycamp)])
label(kx - 3, ycamp + 3, "campaign  1", "r")

yA = oy0 + 40
t = head((ox + ow, yA), (-1, 0), "hollow"); poly_line([t, (fx, yA)])
label(fx - 3, yA + 3, "chef  1", "r")
yB = oy0 + 18
t = head((fx, yB), (1, 0), "hollow"); poly_line([(ox + ow, yB), t])
label(ox + ow + 4, yB - 9, "orderBook  0..*")

# ---------- controller ownership (composition, diamond on the owner) ----------
t = head((hx + hw/2, hy0), (0, 1), "filled")
poly_line([t, (hx + hw/2, oy0 + oh)]); label(hx + hw/2 + 5, oy0 + oh + 4, "orders  0..5000")

t = head((hx, hy0 + 30), (1, 0), "filled")
xl = ux + uw + 20
poly_line([t, (xl, hy0 + 30), (xl, cy0 + ch - 16), (cx + cw, cy0 + ch - 16)])
c.saveState(); c.translate(xl + 9, cy0 + ch - 4); c.rotate(90)
label(0, 0, "customers  0..1000"); c.restoreState()

ycown = ky0 + kh - 22
t = head((hx + hw, ycown), (-1, 0), "filled"); poly_line([t, (kx, ycown)])
label(kx - 3, ycown + 3, "campaigns  0..50", "r")

ychef = hy0 + 12
xc = fx + fw - 40
t = head((hx + hw, ychef), (-1, 0), "filled")
poly_line([t, (xc, ychef), (xc, fy0 + fh)])
label(xc - 4, fy0 + fh + 4, "chefs  0..100", "r")

# ---------- legend ----------
lx, ly = 452, 60
c.setStrokeColor(HEAD); c.setFillColor(colors.white); c.rect(lx - 6, ly - 46, 376, 62, fill=1, stroke=1)
c.setFont("Helvetica-Bold", 7); c.setFillColor(HEAD); c.drawString(lx, ly + 6, "Legend"); c.setFillColor(colors.black)
poly_line([(lx, ly - 8), (lx + 22, ly - 8)]); head((lx + 32, ly - 8), (1, 0), "tri"); label(lx + 38, ly - 10, "inheritance (is-a)")
poly_line([(lx, ly - 22), (lx + 20, ly - 22)]); head((lx + 33, ly - 22), (1, 0), "filled"); label(lx + 38, ly - 24, "composition / ownership (diamond on the owner)")
poly_line([(lx, ly - 36), (lx + 20, ly - 36)]); head((lx + 33, ly - 36), (1, 0), "hollow"); label(lx + 38, ly - 38, "aggregation (non-owning pointer)")
label(lx + 212, ly - 10, "#  protected    -  private    +  public")
label(lx + 212, ly - 24, "italic = abstract / static members")
label(lx + 212, ly - 38, "Chef.h and Order.h: forward declarations")

c.showPage(); c.save()
print("ok", OUT)
