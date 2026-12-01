/*
	Program: dOS-CLI; Module: Kernel; Architecture: i386, 32-bit; File: isr_stubs.S
	Copyright (C) 2026  DustAtom  <DustAtom.dev@proton.me>

	dOS-CLI is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	dOS-CLI is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

.text

.globl isr0
isr0:
    pushl $0
    pushl $0
    jmp isr_common

.globl isr1
isr1:
    pushl $0
    pushl $1
    jmp isr_common

.globl isr2
isr2:
    pushl $0
    pushl $2
    jmp isr_common

.globl isr3
isr3:
    pushl $0
    pushl $3
    jmp isr_common

.globl isr4
isr4:
    pushl $0
    pushl $4
    jmp isr_common

.globl isr5
isr5:
    pushl $0
    pushl $5
    jmp isr_common

.globl isr6
isr6:
    pushl $0
    pushl $6
    jmp isr_common

.globl isr7
isr7:
    pushl $0
    pushl $7
    jmp isr_common

.globl isr8
isr8:
    pushl $8
    jmp isr_common

.globl isr9
isr9:
    pushl $0
    pushl $9
    jmp isr_common

.globl isr10
isr10:
    pushl $10
    jmp isr_common

.globl isr11
isr11:
    pushl $11
    jmp isr_common

.globl isr12
isr12:
    pushl $12
    jmp isr_common

.globl isr13
isr13:
    pushl $13
    jmp isr_common

.globl isr14
isr14:
    pushl $14
    jmp isr_common

.globl isr15
isr15:
    pushl $0
    pushl $15
    jmp isr_common

.globl isr16
isr16:
    pushl $0
    pushl $16
    jmp isr_common

.globl isr17
isr17:
    pushl $17
    jmp isr_common

.globl isr18
isr18:
    pushl $0
    pushl $18
    jmp isr_common

.globl isr19
isr19:
    pushl $0
    pushl $19
    jmp isr_common

.globl isr20
isr20:
    pushl $0
    pushl $20
    jmp isr_common

.globl isr21
isr21:
    pushl $21
    jmp isr_common

.globl isr22
isr22:
    pushl $0
    pushl $22
    jmp isr_common

.globl isr23
isr23:
    pushl $0
    pushl $23
    jmp isr_common

.globl isr24
isr24:
    pushl $0
    pushl $24
    jmp isr_common

.globl isr25
isr25:
    pushl $0
    pushl $25
    jmp isr_common

.globl isr26
isr26:
    pushl $0
    pushl $26
    jmp isr_common

.globl isr27
isr27:
    pushl $0
    pushl $27
    jmp isr_common

.globl isr28
isr28:
    pushl $0
    pushl $28
    jmp isr_common

.globl isr29
isr29:
    pushl $29
    jmp isr_common

.globl isr30
isr30:
    pushl $30
    jmp isr_common

.globl isr31
isr31:
    pushl $0
    pushl $31
    jmp isr_common

.globl isr32
isr32:
    pushl $0
    pushl $32
    jmp isr_common

.globl isr33
isr33:
    pushl $0
    pushl $33
    jmp isr_common

.globl isr34
isr34:
    pushl $0
    pushl $34
    jmp isr_common

.globl isr35
isr35:
    pushl $0
    pushl $35
    jmp isr_common

.globl isr36
isr36:
    pushl $0
    pushl $36
    jmp isr_common

.globl isr37
isr37:
    pushl $0
    pushl $37
    jmp isr_common

.globl isr38
isr38:
    pushl $0
    pushl $38
    jmp isr_common

.globl isr39
isr39:
    pushl $0
    pushl $39
    jmp isr_common

.globl isr40
isr40:
    pushl $0
    pushl $40
    jmp isr_common

.globl isr41
isr41:
    pushl $0
    pushl $41
    jmp isr_common

.globl isr42
isr42:
    pushl $0
    pushl $42
    jmp isr_common

.globl isr43
isr43:
    pushl $0
    pushl $43
    jmp isr_common

.globl isr44
isr44:
    pushl $0
    pushl $44
    jmp isr_common

.globl isr45
isr45:
    pushl $0
    pushl $45
    jmp isr_common

.globl isr46
isr46:
    pushl $0
    pushl $46
    jmp isr_common

.globl isr47
isr47:
    pushl $0
    pushl $47
    jmp isr_common

.globl isr48
isr48:
    pushl $0
    pushl $48
    jmp isr_common

.globl isr49
isr49:
    pushl $0
    pushl $49
    jmp isr_common

.globl isr50
isr50:
    pushl $0
    pushl $50
    jmp isr_common

.globl isr51
isr51:
    pushl $0
    pushl $51
    jmp isr_common

.globl isr52
isr52:
    pushl $0
    pushl $52
    jmp isr_common

.globl isr53
isr53:
    pushl $0
    pushl $53
    jmp isr_common

.globl isr54
isr54:
    pushl $0
    pushl $54
    jmp isr_common

.globl isr55
isr55:
    pushl $0
    pushl $55
    jmp isr_common

.globl isr56
isr56:
    pushl $0
    pushl $56
    jmp isr_common

.globl isr57
isr57:
    pushl $0
    pushl $57
    jmp isr_common

.globl isr58
isr58:
    pushl $0
    pushl $58
    jmp isr_common

.globl isr59
isr59:
    pushl $0
    pushl $59
    jmp isr_common

.globl isr60
isr60:
    pushl $0
    pushl $60
    jmp isr_common

.globl isr61
isr61:
    pushl $0
    pushl $61
    jmp isr_common

.globl isr62
isr62:
    pushl $0
    pushl $62
    jmp isr_common

.globl isr63
isr63:
    pushl $0
    pushl $63
    jmp isr_common

.globl isr64
isr64:
    pushl $0
    pushl $64
    jmp isr_common

.globl isr65
isr65:
    pushl $0
    pushl $65
    jmp isr_common

.globl isr66
isr66:
    pushl $0
    pushl $66
    jmp isr_common

.globl isr67
isr67:
    pushl $0
    pushl $67
    jmp isr_common

.globl isr68
isr68:
    pushl $0
    pushl $68
    jmp isr_common

.globl isr69
isr69:
    pushl $0
    pushl $69
    jmp isr_common

.globl isr70
isr70:
    pushl $0
    pushl $70
    jmp isr_common

.globl isr71
isr71:
    pushl $0
    pushl $71
    jmp isr_common

.globl isr72
isr72:
    pushl $0
    pushl $72
    jmp isr_common

.globl isr73
isr73:
    pushl $0
    pushl $73
    jmp isr_common

.globl isr74
isr74:
    pushl $0
    pushl $74
    jmp isr_common

.globl isr75
isr75:
    pushl $0
    pushl $75
    jmp isr_common

.globl isr76
isr76:
    pushl $0
    pushl $76
    jmp isr_common

.globl isr77
isr77:
    pushl $0
    pushl $77
    jmp isr_common

.globl isr78
isr78:
    pushl $0
    pushl $78
    jmp isr_common

.globl isr79
isr79:
    pushl $0
    pushl $79
    jmp isr_common

.globl isr80
isr80:
    pushl $0
    pushl $80
    jmp isr_common

.globl isr81
isr81:
    pushl $0
    pushl $81
    jmp isr_common

.globl isr82
isr82:
    pushl $0
    pushl $82
    jmp isr_common

.globl isr83
isr83:
    pushl $0
    pushl $83
    jmp isr_common

.globl isr84
isr84:
    pushl $0
    pushl $84
    jmp isr_common

.globl isr85
isr85:
    pushl $0
    pushl $85
    jmp isr_common

.globl isr86
isr86:
    pushl $0
    pushl $86
    jmp isr_common

.globl isr87
isr87:
    pushl $0
    pushl $87
    jmp isr_common

.globl isr88
isr88:
    pushl $0
    pushl $88
    jmp isr_common

.globl isr89
isr89:
    pushl $0
    pushl $89
    jmp isr_common

.globl isr90
isr90:
    pushl $0
    pushl $90
    jmp isr_common

.globl isr91
isr91:
    pushl $0
    pushl $91
    jmp isr_common

.globl isr92
isr92:
    pushl $0
    pushl $92
    jmp isr_common

.globl isr93
isr93:
    pushl $0
    pushl $93
    jmp isr_common

.globl isr94
isr94:
    pushl $0
    pushl $94
    jmp isr_common

.globl isr95
isr95:
    pushl $0
    pushl $95
    jmp isr_common

.globl isr96
isr96:
    pushl $0
    pushl $96
    jmp isr_common

.globl isr97
isr97:
    pushl $0
    pushl $97
    jmp isr_common

.globl isr98
isr98:
    pushl $0
    pushl $98
    jmp isr_common

.globl isr99
isr99:
    pushl $0
    pushl $99
    jmp isr_common

.globl isr100
isr100:
    pushl $0
    pushl $100
    jmp isr_common

.globl isr101
isr101:
    pushl $0
    pushl $101
    jmp isr_common

.globl isr102
isr102:
    pushl $0
    pushl $102
    jmp isr_common

.globl isr103
isr103:
    pushl $0
    pushl $103
    jmp isr_common

.globl isr104
isr104:
    pushl $0
    pushl $104
    jmp isr_common

.globl isr105
isr105:
    pushl $0
    pushl $105
    jmp isr_common

.globl isr106
isr106:
    pushl $0
    pushl $106
    jmp isr_common

.globl isr107
isr107:
    pushl $0
    pushl $107
    jmp isr_common

.globl isr108
isr108:
    pushl $0
    pushl $108
    jmp isr_common

.globl isr109
isr109:
    pushl $0
    pushl $109
    jmp isr_common

.globl isr110
isr110:
    pushl $0
    pushl $110
    jmp isr_common

.globl isr111
isr111:
    pushl $0
    pushl $111
    jmp isr_common

.globl isr112
isr112:
    pushl $0
    pushl $112
    jmp isr_common

.globl isr113
isr113:
    pushl $0
    pushl $113
    jmp isr_common

.globl isr114
isr114:
    pushl $0
    pushl $114
    jmp isr_common

.globl isr115
isr115:
    pushl $0
    pushl $115
    jmp isr_common

.globl isr116
isr116:
    pushl $0
    pushl $116
    jmp isr_common

.globl isr117
isr117:
    pushl $0
    pushl $117
    jmp isr_common

.globl isr118
isr118:
    pushl $0
    pushl $118
    jmp isr_common

.globl isr119
isr119:
    pushl $0
    pushl $119
    jmp isr_common

.globl isr120
isr120:
    pushl $0
    pushl $120
    jmp isr_common

.globl isr121
isr121:
    pushl $0
    pushl $121
    jmp isr_common

.globl isr122
isr122:
    pushl $0
    pushl $122
    jmp isr_common

.globl isr123
isr123:
    pushl $0
    pushl $123
    jmp isr_common

.globl isr124
isr124:
    pushl $0
    pushl $124
    jmp isr_common

.globl isr125
isr125:
    pushl $0
    pushl $125
    jmp isr_common

.globl isr126
isr126:
    pushl $0
    pushl $126
    jmp isr_common

.globl isr127
isr127:
    pushl $0
    pushl $127
    jmp isr_common

.globl isr128
isr128:
    pushl $0
    pushl $128
    jmp isr_common

.globl isr129
isr129:
    pushl $0
    pushl $129
    jmp isr_common

.globl isr130
isr130:
    pushl $0
    pushl $130
    jmp isr_common

.globl isr131
isr131:
    pushl $0
    pushl $131
    jmp isr_common

.globl isr132
isr132:
    pushl $0
    pushl $132
    jmp isr_common

.globl isr133
isr133:
    pushl $0
    pushl $133
    jmp isr_common

.globl isr134
isr134:
    pushl $0
    pushl $134
    jmp isr_common

.globl isr135
isr135:
    pushl $0
    pushl $135
    jmp isr_common

.globl isr136
isr136:
    pushl $0
    pushl $136
    jmp isr_common

.globl isr137
isr137:
    pushl $0
    pushl $137
    jmp isr_common

.globl isr138
isr138:
    pushl $0
    pushl $138
    jmp isr_common

.globl isr139
isr139:
    pushl $0
    pushl $139
    jmp isr_common

.globl isr140
isr140:
    pushl $0
    pushl $140
    jmp isr_common

.globl isr141
isr141:
    pushl $0
    pushl $141
    jmp isr_common

.globl isr142
isr142:
    pushl $0
    pushl $142
    jmp isr_common

.globl isr143
isr143:
    pushl $0
    pushl $143
    jmp isr_common

.globl isr144
isr144:
    pushl $0
    pushl $144
    jmp isr_common

.globl isr145
isr145:
    pushl $0
    pushl $145
    jmp isr_common

.globl isr146
isr146:
    pushl $0
    pushl $146
    jmp isr_common

.globl isr147
isr147:
    pushl $0
    pushl $147
    jmp isr_common

.globl isr148
isr148:
    pushl $0
    pushl $148
    jmp isr_common

.globl isr149
isr149:
    pushl $0
    pushl $149
    jmp isr_common

.globl isr150
isr150:
    pushl $0
    pushl $150
    jmp isr_common

.globl isr151
isr151:
    pushl $0
    pushl $151
    jmp isr_common

.globl isr152
isr152:
    pushl $0
    pushl $152
    jmp isr_common

.globl isr153
isr153:
    pushl $0
    pushl $153
    jmp isr_common

.globl isr154
isr154:
    pushl $0
    pushl $154
    jmp isr_common

.globl isr155
isr155:
    pushl $0
    pushl $155
    jmp isr_common

.globl isr156
isr156:
    pushl $0
    pushl $156
    jmp isr_common

.globl isr157
isr157:
    pushl $0
    pushl $157
    jmp isr_common

.globl isr158
isr158:
    pushl $0
    pushl $158
    jmp isr_common

.globl isr159
isr159:
    pushl $0
    pushl $159
    jmp isr_common

.globl isr160
isr160:
    pushl $0
    pushl $160
    jmp isr_common

.globl isr161
isr161:
    pushl $0
    pushl $161
    jmp isr_common

.globl isr162
isr162:
    pushl $0
    pushl $162
    jmp isr_common

.globl isr163
isr163:
    pushl $0
    pushl $163
    jmp isr_common

.globl isr164
isr164:
    pushl $0
    pushl $164
    jmp isr_common

.globl isr165
isr165:
    pushl $0
    pushl $165
    jmp isr_common

.globl isr166
isr166:
    pushl $0
    pushl $166
    jmp isr_common

.globl isr167
isr167:
    pushl $0
    pushl $167
    jmp isr_common

.globl isr168
isr168:
    pushl $0
    pushl $168
    jmp isr_common

.globl isr169
isr169:
    pushl $0
    pushl $169
    jmp isr_common

.globl isr170
isr170:
    pushl $0
    pushl $170
    jmp isr_common

.globl isr171
isr171:
    pushl $0
    pushl $171
    jmp isr_common

.globl isr172
isr172:
    pushl $0
    pushl $172
    jmp isr_common

.globl isr173
isr173:
    pushl $0
    pushl $173
    jmp isr_common

.globl isr174
isr174:
    pushl $0
    pushl $174
    jmp isr_common

.globl isr175
isr175:
    pushl $0
    pushl $175
    jmp isr_common

.globl isr176
isr176:
    pushl $0
    pushl $176
    jmp isr_common

.globl isr177
isr177:
    pushl $0
    pushl $177
    jmp isr_common

.globl isr178
isr178:
    pushl $0
    pushl $178
    jmp isr_common

.globl isr179
isr179:
    pushl $0
    pushl $179
    jmp isr_common

.globl isr180
isr180:
    pushl $0
    pushl $180
    jmp isr_common

.globl isr181
isr181:
    pushl $0
    pushl $181
    jmp isr_common

.globl isr182
isr182:
    pushl $0
    pushl $182
    jmp isr_common

.globl isr183
isr183:
    pushl $0
    pushl $183
    jmp isr_common

.globl isr184
isr184:
    pushl $0
    pushl $184
    jmp isr_common

.globl isr185
isr185:
    pushl $0
    pushl $185
    jmp isr_common

.globl isr186
isr186:
    pushl $0
    pushl $186
    jmp isr_common

.globl isr187
isr187:
    pushl $0
    pushl $187
    jmp isr_common

.globl isr188
isr188:
    pushl $0
    pushl $188
    jmp isr_common

.globl isr189
isr189:
    pushl $0
    pushl $189
    jmp isr_common

.globl isr190
isr190:
    pushl $0
    pushl $190
    jmp isr_common

.globl isr191
isr191:
    pushl $0
    pushl $191
    jmp isr_common

.globl isr192
isr192:
    pushl $0
    pushl $192
    jmp isr_common

.globl isr193
isr193:
    pushl $0
    pushl $193
    jmp isr_common

.globl isr194
isr194:
    pushl $0
    pushl $194
    jmp isr_common

.globl isr195
isr195:
    pushl $0
    pushl $195
    jmp isr_common

.globl isr196
isr196:
    pushl $0
    pushl $196
    jmp isr_common

.globl isr197
isr197:
    pushl $0
    pushl $197
    jmp isr_common

.globl isr198
isr198:
    pushl $0
    pushl $198
    jmp isr_common

.globl isr199
isr199:
    pushl $0
    pushl $199
    jmp isr_common

.globl isr200
isr200:
    pushl $0
    pushl $200
    jmp isr_common

.globl isr201
isr201:
    pushl $0
    pushl $201
    jmp isr_common

.globl isr202
isr202:
    pushl $0
    pushl $202
    jmp isr_common

.globl isr203
isr203:
    pushl $0
    pushl $203
    jmp isr_common

.globl isr204
isr204:
    pushl $0
    pushl $204
    jmp isr_common

.globl isr205
isr205:
    pushl $0
    pushl $205
    jmp isr_common

.globl isr206
isr206:
    pushl $0
    pushl $206
    jmp isr_common

.globl isr207
isr207:
    pushl $0
    pushl $207
    jmp isr_common

.globl isr208
isr208:
    pushl $0
    pushl $208
    jmp isr_common

.globl isr209
isr209:
    pushl $0
    pushl $209
    jmp isr_common

.globl isr210
isr210:
    pushl $0
    pushl $210
    jmp isr_common

.globl isr211
isr211:
    pushl $0
    pushl $211
    jmp isr_common

.globl isr212
isr212:
    pushl $0
    pushl $212
    jmp isr_common

.globl isr213
isr213:
    pushl $0
    pushl $213
    jmp isr_common

.globl isr214
isr214:
    pushl $0
    pushl $214
    jmp isr_common

.globl isr215
isr215:
    pushl $0
    pushl $215
    jmp isr_common

.globl isr216
isr216:
    pushl $0
    pushl $216
    jmp isr_common

.globl isr217
isr217:
    pushl $0
    pushl $217
    jmp isr_common

.globl isr218
isr218:
    pushl $0
    pushl $218
    jmp isr_common

.globl isr219
isr219:
    pushl $0
    pushl $219
    jmp isr_common

.globl isr220
isr220:
    pushl $0
    pushl $220
    jmp isr_common

.globl isr221
isr221:
    pushl $0
    pushl $221
    jmp isr_common

.globl isr222
isr222:
    pushl $0
    pushl $222
    jmp isr_common

.globl isr223
isr223:
    pushl $0
    pushl $223
    jmp isr_common

.globl isr224
isr224:
    pushl $0
    pushl $224
    jmp isr_common

.globl isr225
isr225:
    pushl $0
    pushl $225
    jmp isr_common

.globl isr226
isr226:
    pushl $0
    pushl $226
    jmp isr_common

.globl isr227
isr227:
    pushl $0
    pushl $227
    jmp isr_common

.globl isr228
isr228:
    pushl $0
    pushl $228
    jmp isr_common

.globl isr229
isr229:
    pushl $0
    pushl $229
    jmp isr_common

.globl isr230
isr230:
    pushl $0
    pushl $230
    jmp isr_common

.globl isr231
isr231:
    pushl $0
    pushl $231
    jmp isr_common

.globl isr232
isr232:
    pushl $0
    pushl $232
    jmp isr_common

.globl isr233
isr233:
    pushl $0
    pushl $233
    jmp isr_common

.globl isr234
isr234:
    pushl $0
    pushl $234
    jmp isr_common

.globl isr235
isr235:
    pushl $0
    pushl $235
    jmp isr_common

.globl isr236
isr236:
    pushl $0
    pushl $236
    jmp isr_common

.globl isr237
isr237:
    pushl $0
    pushl $237
    jmp isr_common

.globl isr238
isr238:
    pushl $0
    pushl $238
    jmp isr_common

.globl isr239
isr239:
    pushl $0
    pushl $239
    jmp isr_common

.globl isr240
isr240:
    pushl $0
    pushl $240
    jmp isr_common

.globl isr241
isr241:
    pushl $0
    pushl $241
    jmp isr_common

.globl isr242
isr242:
    pushl $0
    pushl $242
    jmp isr_common

.globl isr243
isr243:
    pushl $0
    pushl $243
    jmp isr_common

.globl isr244
isr244:
    pushl $0
    pushl $244
    jmp isr_common

.globl isr245
isr245:
    pushl $0
    pushl $245
    jmp isr_common

.globl isr246
isr246:
    pushl $0
    pushl $246
    jmp isr_common

.globl isr247
isr247:
    pushl $0
    pushl $247
    jmp isr_common

.globl isr248
isr248:
    pushl $0
    pushl $248
    jmp isr_common

.globl isr249
isr249:
    pushl $0
    pushl $249
    jmp isr_common

.globl isr250
isr250:
    pushl $0
    pushl $250
    jmp isr_common

.globl isr251
isr251:
    pushl $0
    pushl $251
    jmp isr_common

.globl isr252
isr252:
    pushl $0
    pushl $252
    jmp isr_common

.globl isr253
isr253:
    pushl $0
    pushl $253
    jmp isr_common

.globl isr254
isr254:
    pushl $0
    pushl $254
    jmp isr_common

.globl isr255
isr255:
    pushl $0
    pushl $255
    jmp isr_common

.section .rodata

.globl isr_stub_table
isr_stub_table:
    .long isr0,   isr1,   isr2,   isr3,   isr4,   isr5,   isr6,   isr7
    .long isr8,   isr9,   isr10,  isr11,  isr12,  isr13,  isr14,  isr15
    .long isr16,  isr17,  isr18,  isr19,  isr20,  isr21,  isr22,  isr23
    .long isr24,  isr25,  isr26,  isr27,  isr28,  isr29,  isr30,  isr31
    .long isr32,  isr33,  isr34,  isr35,  isr36,  isr37,  isr38,  isr39
    .long isr40,  isr41,  isr42,  isr43,  isr44,  isr45,  isr46,  isr47
    .long isr48,  isr49,  isr50,  isr51,  isr52,  isr53,  isr54,  isr55
    .long isr56,  isr57,  isr58,  isr59,  isr60,  isr61,  isr62,  isr63
    .long isr64,  isr65,  isr66,  isr67,  isr68,  isr69,  isr70,  isr71
    .long isr72,  isr73,  isr74,  isr75,  isr76,  isr77,  isr78,  isr79
    .long isr80,  isr81,  isr82,  isr83,  isr84,  isr85,  isr86,  isr87
    .long isr88,  isr89,  isr90,  isr91,  isr92,  isr93,  isr94,  isr95
    .long isr96,  isr97,  isr98,  isr99,  isr100, isr101, isr102, isr103
    .long isr104, isr105, isr106, isr107, isr108, isr109, isr110, isr111
    .long isr112, isr113, isr114, isr115, isr116, isr117, isr118, isr119
    .long isr120, isr121, isr122, isr123, isr124, isr125, isr126, isr127
    .long isr128, isr129, isr130, isr131, isr132, isr133, isr134, isr135
    .long isr136, isr137, isr138, isr139, isr140, isr141, isr142, isr143
    .long isr144, isr145, isr146, isr147, isr148, isr149, isr150, isr151
    .long isr152, isr153, isr154, isr155, isr156, isr157, isr158, isr159
    .long isr160, isr161, isr162, isr163, isr164, isr165, isr166, isr167
    .long isr168, isr169, isr170, isr171, isr172, isr173, isr174, isr175
    .long isr176, isr177, isr178, isr179, isr180, isr181, isr182, isr183
    .long isr184, isr185, isr186, isr187, isr188, isr189, isr190, isr191
    .long isr192, isr193, isr194, isr195, isr196, isr197, isr198, isr199
    .long isr200, isr201, isr202, isr203, isr204, isr205, isr206, isr207
    .long isr208, isr209, isr210, isr211, isr212, isr213, isr214, isr215
    .long isr216, isr217, isr218, isr219, isr220, isr221, isr222, isr223
    .long isr224, isr225, isr226, isr227, isr228, isr229, isr230, isr231
    .long isr232, isr233, isr234, isr235, isr236, isr237, isr238, isr239
    .long isr240, isr241, isr242, isr243, isr244, isr245, isr246, isr247
    .long isr248, isr249, isr250, isr251, isr252, isr253, isr254, isr255
