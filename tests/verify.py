"""Black-box console tests. Pass the paths to the Format A and Format B executables.
Only temporary directories are used. No pip packages required. Python 3.8+.
"""
from pathlib import Path
import hashlib
import subprocess
import sys
import tempfile

def check(value, message):
    if not value:
        raise AssertionError(message)

def run(app, folder, lines, code=0):
    payload = lines if isinstance(lines,str) else '\n'.join(str(x) for x in lines)+'\n'
    p = subprocess.run([str(app)],cwd=folder,input=payload,text=True,capture_output=True,timeout=90)
    check(p.returncode==code and not p.stderr, (p.returncode,p.stderr,p.stdout[-1300:]))
    if code == 0:
        check("Goodbye." in p.stdout, p.stdout)
    return p.stdout

def has(out,*expected):
    for token in expected:
        check(token in out, (token,out[-2000:]))

def body_hash(body):
    return b'SHA256 '+hashlib.sha256(body).hexdigest().encode()+b'\n'+body

def suite(app,other,root):
    results={}
    def passed(key,case,expect,actual):
        results[key]=(case,expect,actual)
    def subdir(name):
        p=root/name
        p.mkdir()
        return p

    example=subdir('example')
    workflow=(Path(__file__).resolve().parent.parent/'example'/'workflow.in').read_text()
    out=run(app,example,workflow)
    has(out,"Welcome, Campus Manager!", "Welcome, Wei Tan!", "Welcome, Aina Lee!",
        "[J101] Pending", "[J101] In Progress", "[J101] Completed", "Service history (5)",
        "In Progress -> Completed", "Pending queue is empty.")
    check("Error:" not in out and 'Input ended' not in out and out.count("Saved.")==7, out)
    passed("C01","Run the example with all three menus","Complete J101, 5 events and empty FIFO","7 changes saved, all three roles and 5 events seen")
    p=example/'scfms.txt'
    saved=p.read_bytes()
    check(b'ManagerDemo1' not in saved and b'RequestDemo1' not in saved, "Raw credential stored")
    check(saved == body_hash(saved.split(b'\n',1)[1]), "Digest mismatch")
    out=run(other,example,['R01','RequestDemo1',9,2,'j101',0,0])
    has(out,'Loaded saved data.', '[J101] Completed', 'Technician T01', 'Target 2030-01-15',
        'Replaced the faulty fittings', 'Service history (5)')
    check(saved==p.read_bytes(),"Read action rewrote data")
    passed("C02","Restart sample in other edition","Keep owner, technician, target, completion and history","Both formats read the same snapshot, no rewrite")

    area=subdir('registry')
    data=area/'scfms.txt'
    backup=area/'scfms.bak'
    pw="Testing123"
    manager=['M001',pw]
    def register(kind,uid):
        return [1,kind,'Demo '+uid,uid,'demo@um.test',pw]
    out=run(app,area,['tiny',pw,'fake',pw,'M001','wrongpass']+manager+
            ['?',-1,'2x',99,6,4,3,4,5,1,0,0])
    has(out,'at least 8','Invalid user ID or passphrase','Enter a menu number.',
        'Invalid menu selection.','unavailable for your role','Pending queue is empty.','Matches 0')
    check(out.count('Invalid user ID or passphrase')==2 and 'Saved.' not in out, out)
    passed("C03","First run, invalid login and menu input","Reject wrong types, role choices and empty dispatch","Two failed logins, bad inputs rejected and menu recovered")

    out=run(app,area,manager+register(2,'R1')+register(1,'T1')+register(2,'R2')+register(1,'T2')
        +register(1,'r1')+register(2,'0')+register(2,'Bad ID')+[1,1,'Name','B','invalid',pw,
        2,'missing',2,'M001',3,5,0,0])
    has(out,'Duplicate user ID','reserved for exit','ID accepts only','Enter an email',
        'User not found', 'Cannot remove the manager','T2 | Technician','R2 | Requester')
    check(out.count("Saved.")==4, out)
    passed("C04","Register two requesters and two technicians","Save 4 and reject invalid user records","4 saved, duplicate, ID, email and removal errors shown")

    out=run(app,area,manager+register(1,'T3')+register(2,'R3')+[2,'T3',2,'R3',0,0])
    check(out.count("Saved.")==4, out)
    out=run(other,area,['T3',pw,'R3',pw,0])
    check(out.count("Invalid user ID or passphrase")==2,out)
    passed("C05","Remove both unused user types, then restart","Neither account can sign in","Both deleted IDs failed login after reload")

    detail='Panel "A" near C:\\Lab 2'
    def submit(key):return [8,key,'Hall A','Lights','Intermittent']
    out=run(app,area,['R1',pw]+submit("Z9")+submit("A2")+submit("B1")+submit("z9")
            +[10,'Z9','North Lab 2','Cooling',detail,11,'A2','Same unit',9,2,'A2',0,0])
    has(out,'Duplicate request ID','[A2] Cancelled','Pending -> Cancelled','Same unit',detail)
    check(out.count("Saved.")==5, out)
    pending=data.read_bytes()
    check(b'QUEUE 2\nQ "Z9"\nQ "B1"\n' in pending,pending)
    passed("C06","Submit Z9, A2, B1, edit Z9 and cancel A2","Keep Z9 then B1 and reject a duplicate","Saved queue is Z9, B1 and cancelled history retained")

    out=run(other,area,manager+[3,4,3,3,1,'z9',3,3,2,'h LaB',3,3,3,'Ooli',3,3,1,'Z',0,0])
    has(out,'1. Z9\n2. B1',detail,'Matches 0')
    check(out.count('Matches 1')==3 and out.count(detail)==3,out)
    passed("C07","Reload and search by all three fields","3 hits and exact-ID miss, punctuation survives","3 single hits, 1 miss, quotes and backslash retained")
    out=run(app,area,['R2',pw,9,1,9,2,'Z9',11,'Z9','Other',9,3,2,'Lab',4,0,0])
    has(out,'access denied','Matches 0','unavailable for your role')
    check(detail not in out and data.read_bytes()==pending,out)
    passed("C08","Another requester tries private access","Hide details, block changes and dispatch","No private text and identical saved bytes")

    out=run(app,area,manager+[4,'R1','2029-01-01',4,'T9','2029-01-01',4,'T1','2029-02-29',
        5,4,'missing','2027-01-01',2,'R1',3,4,0,0])
    has(out,'Invalid technician ID','Invalid date','access denied','Removal refused','1. Z9\n2. B1')
    check(data.read_bytes()==pending,out)
    passed("C09","Try invalid dispatch, due date, IDs and deletion","No queue movement and no save","Same snapshot and Z9 still first")

    out=run(other,area,manager+[5,4,'Z9','2000-02-29',5,3,4,'T1','=',4,'T2','2099-12-31',
        4,5,4,'B1','2099-12-30',2,'T1',3,5,0,0])
    has(out,'[Z9] Pending | OVERDUE','[Z9] In Progress | OVERDUE',
        'Technician T1 | Target 2000-02-29','Technician T2 | Target 2099-12-30',
        'Pending queue is empty','Removal refused')
    check(out.count('Saved.')==4 and out.count("Open jobs 1")>=2, out)
    assigned=data.read_bytes()
    passed("C10","Set overdue target, assign twice, change target","T1 gets Z9, T2 gets B1 and next dispatch fails","Both links and dates correct, empty queue blocked")

    out=run(app,area,['T2',pw,6,1,6,2,'Z9',7,1,'Z9','No',7,2,'Z9','No',6,4,2,'North',0,
                      'R1',pw,11,'B1','late',10,'Z9',0,0])
    check(out.count('access denied')==3 and detail not in out and data.read_bytes()==assigned,out)
    has(out,'[B1] In Progress','Matches 0','Only a pending request can be cancelled',
        'Only a pending request can be edited')
    passed("C11","Other technician and late requester attempt changes","Deny other jobs, late edit and cancellation","Three access denials, both late changes blocked")
    out=run(app,area,['T1',pw,6,3,7,1,'Z9','Checked power',7,2,'Z9','Installed new control',
            7,2,'Z9','Twice',6,2,'Z9',6,3,0,0])
    has(out,'[Z9] In Progress | OVERDUE','[Z9] Completed','Service history (6)',
        'In Progress -> In Progress | Checked power','In Progress -> Completed | Installed new control',
        'Completion requires','Matches 0')
    check('[Z9] Completed | OVERDUE' not in out and out.count('Saved.')==2, out)
    completed=data.read_bytes()
    previous=backup.read_bytes()
    passed("C12","Record progress, complete and retry","Six events, terminal completion, no overdue flag","Two changes saved, repeat rejected and overdue list empty")
    out=run(other,area,manager+[5,1,5,2,5,3,3,2,'Z9',3,1,5,4,'Z9','2029-01-01',4,0,0])
    has(out,'[Z9] Completed','[A2] Cancelled','[B1] In Progress','Service history (6)',
        'Cannot change the target','Pending queue is empty','Matches 3','Matches 0')
    check(out.count("Matches 1")==2 and data.read_bytes()==completed,out)
    passed("C13","Restart mixed active, completed and cancelled jobs","Active 1, completed 1, overdue 0, total 3","Filters matched, no closed reassignment or target edit")

    out=run(app,area,['R1',pw,8,'HALF','Hall'])
    has(out,'Input ended. Incomplete action discarded.')
    check(data.read_bytes()==completed,out)
    passed("C14","End input halfway through a form","Exit cleanly and preserve snapshot","EOF detected, saved bytes unchanged")
    (area/'scfms.tmp').mkdir()
    out=run(app,area,['R1',pw]+submit('FAIL'),1)
    has(out,'Expected regular file','Stopped:')
    check('Saved.' not in out and data.read_bytes()==completed and backup.read_bytes()==previous,out)
    (area/'scfms.tmp').rmdir()
    passed("C15","Block temporary file with a directory","Report write failure and retain both files","Nonzero exit, no success message, both copies identical")

    data.write_bytes(completed[:-12])
    out=run(app,area,['no'],1)
    has(out,'Checksum mismatch','Recovery declined')
    check(data.read_bytes()==completed[:-12] and backup.read_bytes()==previous,out)
    out=run(app,area,['RESTORE','T1',pw,6,2,'Z9',0,0])
    has(out,'Backup restored.','[Z9] In Progress','Checked power')
    check(data.read_bytes()==previous and (area/'scfms.damaged').read_bytes()==completed[:-12],out)
    passed("C16","Truncate primary, decline and then approve restore","Preserve damage and recover the previous save","Old In Progress job restored and damaged file preserved")
    data.unlink()
    out=run(other,area,['RESTORE',0])
    has(out,'Backup restored.')
    check(data.read_bytes()==previous,out)
    passed("C17","Missing primary with a backup","Require explicit restore instead of new setup","Recovered byte-for-byte from the backup")

    bad=subdir('bad')
    file=bad/'scfms.txt'
    for damaged in [b'',b'not a file\n',completed[:-1]]:
        file.write_bytes(damaged)
        out=run(app,bad,'',1)
        has(out,'Primary data rejected.','No valid backup')
        check(file.read_bytes()==damaged,out)
    (bad/'scfms.bak').write_text('also bad')
    out=run(app,bad,'',1)
    has(out,'Stopped:')
    check(file.read_bytes()==completed[:-1],out)
    passed("C18","Empty, junk, truncated and double-bad snapshots","Fail safely without initialization","All four invalid cases exited without overwriting data")

    broken=subdir('broken')
    file=broken/'scfms.txt'
    variants=[
        (pending,b'Q "Z9"\nQ "B1"',b'Q "B1"\nQ "Z9"','queue order'),
        (pending,b'Q "B1"',b'Q "Z9"','queue order'),
        (pending,b'Q "B1"',b'Q "A2"','queue order'),
        (pending,b'R "B1"',b'R "Z9"','Duplicate request ID'),
        (pending,b'R "Z9" "R1"',b'R "Z9" "GHOST"','Invalid requester link'),
        (assigned,b'2 "T1" "2000',b'2 "R1" "2000','Invalid technician link'),
        (completed,b'"T1" 2 3',b'"T2" 2 3','Invalid history transition'),
        (completed,b'"T1" 2 3',b'"T1" 1 3','Broken history chain'),
        (completed,b'3 "T1" "2000-02-29"',b'3 "T1" "2000-02-28"','disagrees'),
        (completed,b'QUEUE 0\nEND',b'QUEUE 1\nQ "Z9"\nEND','extra queue'),
        (completed,b'U 2 "R2"',b'U 2 "R1"','Duplicate user ID'),
        (completed,b'END\n',b'END\nextra\n','Unexpected content'),
        (completed,b'REQUESTS 3',b'REQUESTS -1','Invalid record count'),
        (completed,b'3 "T1" "2000-',b'8 "T1" "2000-','Bad status code')]
    for source,original,replace,why in variants:
        body=source.split(b'\n',1)[1]
        check(original in body, original)
        changed=body_hash(body.replace(original,replace,1))
        file.write_bytes(changed)
        out=run(app,broken,'',1)
        has(out,why,'No valid backup')
        check(file.read_bytes()==changed,out)
    passed("C19","14 malformed records with recomputed checksums","Reject broken links, order, events, duplicates and counts","All 14 failed semantic checks without rewriting files")

    legacy=subdir('legacy')
    old=legacy/'users.txt'
    original=b'"Technician" "Lee Jun" "t8" "lee@um.test"\n"Requester" "Jane Tan" "r8" "j@um.test"\n'
    old.write_bytes(original)
    out=run(app,legacy,[pw,'IMPORT',pw,pw,'R8',pw,8,'J8','Lab','Door','Stuck',0,0])
    has(out,'Imported users: 2','Welcome, Jane Tan!','[J8] Pending')
    out=run(other,legacy,manager+[4,'T8','2028-02-29',0,'T8',pw,6,1,0,0])
    has(out,'Welcome, Lee Jun!','[J8] In Progress')
    check(old.read_bytes()==original,out)
    passed("C20","Import original Member 1 users.txt and restart","Both imported accounts work and old file stays intact","R8 submitted and T8 saw the assignment in the other edition")
    malformed=subdir('malformed')
    (malformed/'users.txt').write_text('"Requester" "Incomplete"\n')
    out=run(app,malformed,[pw,'IMPORT'],1)
    has(out,'Incomplete user record')
    check(not (malformed/'scfms.txt').exists(),out)
    passed("C21","Try incomplete legacy import","Reject without a partial database","No primary created")
    # A truncated first field can otherwise look like clean EOF to loadUsers().
    for row, message in [(b'"Technician', 'Incomplete user record'),
                         (b'"Requester" "Lee" "R1" "lee@um.test" extra', 'Unexpected data')]:
        source = malformed/'users.txt'
        source.write_bytes(row)
        out = run(app, malformed, [pw, 'IMPORT'], 1)
        has(out, message)
        check(source.read_bytes() == row and not (malformed/'scfms.txt').exists(), out)
    passed("C22", "Truncated role and extra field", "Reject both before importing",
           "User file retained and no database created")
    edits = subdir("edits")
    out = run(app, edits, [pw]+manager+register(2, 'R1')+register(2, 'R2')+
              [0,'R1',pw]+submit("X1")+submit("X2")+ [10,'X1','','','New bulb needed',0,0])
    has(out, "Campus location [Hall A]", "New bulb needed")
    snapshot = (edits/'scfms.txt').read_bytes()
    out = run(other, edits, ['R1',pw,10,'X1','','','',9,2,'X1',0]+manager+[3,4,0,0])
    has(out, "No changes made.", "Hall A | Lights", "New bulb needed",
        "Service history (2)", "1. X1\n2. X2")
    check("Saved." not in out and snapshot == (edits/'scfms.txt').read_bytes(), out)
    out = run(app, edits, ['R2',pw,10,'X1',0,0])
    has(out, "access denied")
    check("New bulb needed" not in out and "Hall A" not in out, out)
    passed("C23", "Partial edit, no change and other requester", "Preserve fields, history and FIFO",
           "Description changed once, queue unchanged, another requester saw no details")
    return results

if __name__=='__main__':
    if len(sys.argv)!=3: raise SystemExit("Usage: python verify.py PATH_TO_FORMAT_A PATH_TO_FORMAT_B")
    a,b=(Path(p).resolve() for p in sys.argv[1:])
    with tempfile.TemporaryDirectory(prefix="scfms_check_") as area:
        root=Path(area)
        for name,first,other in [('A',a,b),('B',b,a)]:
            target=root/name
            target.mkdir()
            actual=suite(first,other,target)
            for number,values in actual.items():
                print(name,number,*values,'PASS',sep='\t')
