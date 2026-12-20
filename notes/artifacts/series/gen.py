import json,re,os
D=os.path.dirname(os.path.abspath(__file__))
shell=open(f'{D}/shell.html').read()
urls=json.load(open(f'{D}/urls.json')) if os.path.exists(f'{D}/urls.json') else {}
SERIES=[('p1','1. Why bytecode'),('p2','2. Growing a chunk'),('p5','3. Constants & operands'),('p3','4. Disassembler'),('p4','5. Compile vs run time')]
def nav(cur):
    return ''.join(f'<a href="{urls.get(k,"#")}"{" class=\"cur\" aria-current=\"page\"" if k==cur else ""}>{t}</a>' for k,t in SERIES)
def parse(text):
    out={};key=None
    for line in text.split('\n'):
        m=re.match(r'^@@(\w+)\s?(.*)$',line)
        if m:
            key=m.group(1);out[key]=m.group(2)+('\n' if m.group(2) else '');continue
        out[key]+=line+'\n'
    return {k:v.strip('\n') for k,v in out.items()}
flow=parse(open(f'{D}/flow.html').read())
for p,_ in SERIES:
    if os.path.exists(f'{D}/{p}.txt'):
        d=parse(open(f'{D}/{p}.txt').read());h=shell
    else:
        d={};h=open(f'{D}/{p}.html').read()
    d['NAV']=nav(p)
    for k,v in flow.items(): h=h.replace('{{'+k+'}}',v)
    d['PAGE']=p;d['FURLS']=json.dumps(urls)
    for k,v in d.items(): h=h.replace('{{'+k+'}}',v)
    assert '{{' not in h, re.findall(r'\{\{\w+\}\}',h)
    os.makedirs(f'{D}/out/{p}',exist_ok=True)
    open(f'{D}/out/{p}/index.html','w').write(h)
    js=re.search(r'<script>\n(\{.*\})\n</script>',h,re.S).group(1)
    open(f'{D}/out/{p}/all.js','w').write(js)
print('ok')
