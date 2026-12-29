"""Optional data refresh. Pass Kaikki Chinese JSONL and generated hanzi.tsv.
Requires opencc-python-reimplemented. See Wiktionary-NOTICE for attribution.
"""
import json
import sys
from collections import defaultdict
from opencc import OpenCC

cc = OpenCC('t2s')
lookup = {line.split('\t')[1] for line in open(sys.argv[2], encoding='utf8')}
entries = defaultdict(list)
for line in open(sys.argv[1], encoding='utf8'):
    record = json.loads(line)
    title = record['word']
    if title not in lookup:
        continue
    for sense in record.get('senses', []):
        if sense.get('form_of') or sense.get('alt_of'):
            continue
        for gloss in sense.get('glosses', []):
            if '__' in gloss or '請見' in gloss or '请见' in gloss:
                continue
            gloss = gloss.lstrip('^‡ ')
            if not 2 <= len(gloss) <= 100 or len(entries[title]) >= 3:
                continue
            text = cc.convert(' '.join(gloss.split()))
            if text != cc.convert(title) and text not in entries[title]:
                entries[title].append(text)
for title, values in sorted(entries.items()):
    if values:
        print(title, '；'.join(values), sep='\t')
