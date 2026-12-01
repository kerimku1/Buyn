# CTP-6 Questions to ask suppliers

**Status:** draft. English + Chinese. **Do not send these** until Mukhamed approves the CTP-4 list and any contact. Nothing is ordered.

Use the PM / business lists below at actuator, CNC, PCB, and rehab meetings. Electrical’s technical list is in the next section, copied as received.

---

## PM / business questions

### Actuator (OpenELAB / SteadyWin, and any alternative)

1. Can we buy or pick up one unit of SKU **SW-GIM8108-8-S68-2E** in or near Shenzhen, and what is the price and lead time for qty 1?
   我们能否在深圳或附近采购或自提一件 SKU **SW-GIM8108-8-S68-2E**？单件价格和交期是多少？
2. What is the price and lead time at quantities 10, 100, and 1,000 of that same configuration (GDS68 + dual encoder, no brake)?
   同一配置（GDS68 + 双编码器、无刹车）在 10 / 100 / 1,000 台时的价格和交期是多少？
3. What is the minimum order quantity (MOQ) after the first sample, and can the first unit be a sample?
   首件之后的起订量（MOQ）是多少？第一件可否按样品购买？
4. What warranty is included, and what does it exclude (encoder, driver, burned MOSFETs, shipping)?
   质保期和范围是什么？哪些情况不在保（编码器、驱动器、功率管烧毁、运输损坏）？
5. Do you have CE, FCC, or any medical-device certification for this SKU? Is it sold only as a component, not a medical device?
   该型号是否有 CE、FCC 或任何医疗器械认证？是否仅作为零部件而非医疗器械销售？
6. Can a visit or warehouse pickup be arranged in January, and who is the on-site contact?
   一月份能否安排参观或仓库自提？现场对接人是谁？
7. What payment methods do you accept from a foreign individual (card, Alipay, wire), and will you provide a formal invoice / fapiao and an English packing list?
   能否接受境外个人付款（银行卡、支付宝、电汇）？能否提供正式发票/发票和英文装箱单？
8. If this SKU is out of stock, what is the closest official variant, and how does it differ (encoder, driver, ratio, brake)?
   若该 SKU 缺货，最接近的官方型号是什么，和本型号在编码器、驱动、减速比、刹车上有何不同？

### CNC / sheet metal / anodize (JLCCNC and any other shop quoting CTP-3)

1. Can you quote the attached STEP / 2D drawings at quantities 1, 10, and 100? Please break out material, machining, and finish.
   能否按所附 STEP / 二维图纸报价 1 / 10 / 100 件？请分列材料、加工和表面处理费用。
2. What tolerances can you hold on the indicated dimensions, and which standard do you inspect to?
   标注尺寸能保证的公差是多少？按什么标准检验？
3. Can you black-anodize (matt) 5052 and 6061 as specified, and does anodize add lead time or distort thin parts?
   能否按要求对 5052 和 6061 做黑色亚光阳极氧化？阳极氧化是否增加交期或导致薄件变形？
4. What is the lead time for qty 1 if we need the parts carried back by hand, and how will you pack them?
   若需手提带回，1 件的交期是多少？如何包装？
5. Can you work in imperial stock (6.35 mm / 3.175 mm) or must we change to 6 mm / 3 mm?
   能否使用英制板材（6.35 mm / 3.175 mm），还是必须改为 6 mm / 3 mm？
6. What is the payment term for a first-time foreign customer, and will you issue a formal invoice?
   对首次合作的境外客户，付款条件是什么？能否开具正式发票？

### PCB design and assembly (v2, JLC / PCBWay)

1. Can you help with DFM on a first custom board that includes reinforced isolation and CAN?
   对于一块带加强隔离和 CAN 的首块定制板，能否提供 DFM 支持？
2. Which isolation parts (USB / CAN / power isolators, optocouplers) do you actually stock for assembly, and which are long-lead or no-stock?
   组装时实际有现货的隔离器件（USB / CAN / 电源隔离、光耦）有哪些？哪些是长交期或缺货？
3. What is the assembly MOQ, and the price and lead time at quantities 1, 10, and 100 (PCBA, not bare board only)?
   贴片起订量是多少？1 / 10 / 100 套（含组装，不只是光板）的价格和交期是多少？
4. Do you offer a first-article / X-ray / isolation-spacing inspection, and what does it cost?
   是否提供首件、X-ray 或隔离间距检查？费用如何？
5. Can you ship to the United States or to a Shenzhen pickup, and what invoice will we receive?
   能否寄到美国或在深圳自提？提供什么样的发票？

### Rehab / exoskeleton companies (OEM or partner)

1. Do you offer OEM / ODM, or only finished products under your brand?
   是否提供 OEM / ODM，还是只销售自有品牌整机？
2. Do you already export, and is export to Kazakhstan possible? Which certifications do you have (NMPA, CE, FDA, or other)?
   是否已有出口？能否出口到哈萨克斯坦？已有哪些认证（NMPA、CE、FDA 或其他）？
3. How is the patient’s intent detected (EMG, force, button, passive motion), and can a joint module be triggered by surface EMG?
   患者意图是如何检测的（肌电、力、按键、被动运动）？关节模块能否由表面肌电触发？
4. What would a small clinical pilot with a neurosurgery partner take on your side?
   若与神经外科合作伙伴做小规模临床试点，贵司需要具备什么条件？
5. Who is the right person for a later follow-up, and can we see a device safely (no one wears a powered Buyn unit)?
   后续对接人是谁？可否在安全条件下观看样机（布扬设备在人体试验门禁签署前不得由任何人穿戴上电）？

### Branded Mean Well counter (if used)

1. Is this an official 明纬 authorized store, and can I see the authenticity check for one LRS-150-24?
   这里是否为明纬授权专卖/经销？可否当场核对一台 LRS-150-24 的防伪？
2. What is the price today, and do you provide a formal invoice?
   今日售价是多少？能否提供正式发票？

---

## EE technical questions (from Buyn Electrical, Dec 1 2026). Nothing is ordered.

**Actuator (OpenELAB / SteadyWin, SKU SW-GIM8108-8-S68-2E)**
1. Does this SKU include the GDS68 driver, the CAN interface and the output-side encoder? Please show them on the actual unit.
2. Can we get the English CAN protocol manual, the wiring diagram, the STEP model, the firmware version and the Type-C configuration tool?
3. Is a 120 Ω CAN terminator built in, and can it be switched off?
4. Can the driver store a phase-current limit in non-volatile memory, enforced with no host connected? What is the maximum, and how is it set? This decides the D-009 route.
5. If CAN goes quiet, does the driver have a timeout that cuts torque? What is the default?
6. When 24 V is cut mid-motion, does the motor coast or brake? How high can the regen voltage on the 24 V bus go when the motor is backdriven?
7. What are the continuous and peak current at 24 V, and the inrush at power-on?
8. What are the default CAN bitrate and node ID, and can they be changed?
9. Is the driver's CAN ground tied to the motor power ground? This affects the ISO1042 wiring.
10. What are the connector types, and are mating plugs included?
11. Before paying: power it from a current-limited 24 V supply, connect with the config tool, jog it, read both encoders, and check the label matches the SKU.

**24 V PSU and e-stop parts (Shenzhen)**
12. PSU: which safety standard is it certified to (IEC 62368-1 or better)? Is the output isolated from mains earth? Does it have short-circuit and over-voltage protection, and does it tolerate regen pushed back into its output?
13. 2NC e-stop: is a DC rating printed on the contact block, at least 24 V DC and the motor-path current? If not, we need a DC contactor alternative.
14. Relay F4 and fuse holders: please show the datasheet DC ratings before buying. AC-only ratings don't count.

The isolation parts (USB isolator and isolated CAN) stay on the US order, so Shenzhen gets no isolation substitutes.
